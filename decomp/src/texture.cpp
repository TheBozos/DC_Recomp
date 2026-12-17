// CTextureManager: the loaded textures by name or index (methods at 0x131180.. in SCUS_971.11).
#include "dc/decomp/routine.h"

#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kTextures = 0x10f8;  // the CTexture array (0x50 bytes each); the first is the fallback
        constexpr uint32_t kTextureSize = 0x50;
        constexpr uint32_t kFindHandle = 0x131180; // int CTextureManager::(name lookup)(char *, int): not decompiled

        // CTexture *CTextureManager::GetTexture(int i): texture i, or the first when i is out of range.
        uint32_t texture(const Call &call, uint32_t self, int32_t i)
        {
            const int32_t count = static_cast<int32_t>(*Ptr<uint32_t>{call.ram, self});
            if (i < 0 || i >= count)
                return self + kTextures;
            return self + kTextures + static_cast<uint32_t>(i) * kTextureSize;
        }

        // int CTextureManager::GetTextureHandle(char *name, int): the lookup's index (guest code), -1 when not found.
        void handle(const Call &call, uint32_t from)
        {
            if (from != 0x131260)
            {
                call.open(0x10, {{31, 0}});
                if (call.callGuest(8, kFindHandle, 0x131260))
                    return;
            }
            if (static_cast<int64_t>(call.ctx->r[2].ud[0]) < 0)
                call.leave(2, 0xffffffffu);
            call.close(0x10, {{31, 0}});
        }
    }

    DC_ROUTINE(0x131290, "GetTexture__15CTextureManagerFi", leaf, v0)
    {
        const int32_t i = static_cast<int32_t>(call.arg(1));
        call.ret(texture(call, call.arg(0), i));
    }

    DC_ROUTINE(0x131250, "GetTextureHandle__15CTextureManagerFPci", calls, v0) { handle(call, call.from); }
    DC_RESUMES(0x131250, 0x131260);

    // CTexture *CTextureManager::GetTexture(char *name, int): by name; nullptr when not found.
    DC_ROUTINE(0x1312d0, "GetTexture__15CTextureManagerFPci", calls, v0)
    {
        switch (call.from)
        {
        case 0x1312e8: goto found;
        case 0x13130c: goto done;
        default: break;
        }
        call.open(0x20, {{31, 0x10}, {16, 0}});
        call.leaveCopy(16, 4); // this, kept across the call
        if (call.callSite(8, 0x131250, 0x1312e8))
            return;
        handle(call, 0);
        if (call.left())
            return;
    found:
        if (static_cast<int64_t>(call.ctx->r[2].ud[0]) < 0)
            call.ctx->r[2] = {};
        else
        {
            call.leaveCopy(4, 16), call.leaveCopy(5, 2); // GetTexture(this, handle)
            if (call.callSite(8, 0x131290, 0x13130c))
                return;
            call.ret(texture(call, call.ctx->r[16].uw[0], static_cast<int32_t>(call.ctx->r[5].uw[0])));
        }
    done:
        call.close(0x20, {{31, 0x10}, {16, 0}});
    }
    DC_RESUMES(0x1312d0, 0x1312e8, 0x13130c);
}
