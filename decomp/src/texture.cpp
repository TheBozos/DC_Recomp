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

        // int CTextureManager::GetTextureHandle(char *name, int): the lookup's index, -1 when not found.
        int32_t handle(const Call &call, uint32_t frame, uint32_t returnSite)
        {
            GuestCall lookup(call, kFindHandle, returnSite, 8);
            lookup.frame(frame + 0x10).run();
            const int32_t found = static_cast<int32_t>(lookup.v0());
            return found < 0 ? -1 : found;
        }
    }

    DC_ROUTINE(0x131290, "GetTexture__15CTextureManagerFi", leaf, v0)
    {
        const int32_t i = static_cast<int32_t>(call.arg(1));
        call.ret(texture(call, call.arg(0), i));
    }

    DC_ROUTINE(0x131250, "GetTextureHandle__15CTextureManagerFPci", calls, v0)
    {
        call.ret(static_cast<uint32_t>(handle(call, 0, 0x131260)));
    }

    // CTexture *CTextureManager::GetTexture(char *name, int): by name; nullptr when not found.
    DC_ROUTINE(0x1312d0, "GetTexture__15CTextureManagerFPci", calls, v0)
    {
        const uint32_t self = call.arg(0);
        const auto thisRegister = call.ctx->r[4]; // kept in s0 across the call, all 128 bits
        call.charge(8);
        const int32_t h = handle(call, 0x20, 0x131260);
        if (h < 0)
        {
            call.ctx->r[2] = {};
            return;
        }
        call.ctx->r[4] = thisRegister; // GetTexture(this, handle)
        call.leaveCopy(5, 2);
        call.charge(8);
        call.ret(texture(call, self, h));
    }
}
