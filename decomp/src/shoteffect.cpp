// CSHOT_EFFECT::Draw: a weapon shot's effect drawn in the dungeon (its sprites, set3DSprite, and the GS alpha and Z
// registers set in the draw packet: GS packets the original writes in RAM).
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
    }

    // void CSHOT_EFFECT::Draw(): the shot's sprites drawn.
    DC_FUNCTION(0x1abf20, "Draw__12CSHOT_EFFECTFv", void, CSHOT_EFFECT_Draw, (Pointer<CShotEffect> self))
    {
        Frame<0x80> frame;
        if (!self->shotData)
            return;
        CTextureManager_ReloadTexture(0x1c75870, 0, self->textureGroup);
        int i = 0;
        for (;;)
        {
            if (i >= 8)
                return;
            loopTurned();
            if (self->partOn[i])
            {
                int n = self.address + i * 4528;
                Pointer<CCharacter> character(n + 4544);
                callAt<void>(Pointer<CCharacterVtbl>(Member(CCharacter, vtable, uint32_t(n + 4704)))->step, int(character.address));
                int n2 = (i << 2) + self.address + 41168;
                if (asFloat(Element(CShotEffect, randomRates, uint32_t(n2))) >= 0.0f)
                {
                    callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->getPositionPtr, int(character.address), int(frame + 0x60));
                    Float randomRates = asFloat(Element(CShotEffect, randomRates, uint32_t(n2)));
                    Float f = 2.0f * (randomRates * Float(at_1046f8())) / 2.1474836e+09f;
                    Pointer<FVector>(frame + 0x70)->x = (asFloat(Pointer<FVector>(frame + 0x60)->x) + f - randomRates).bits;
                    Float randomRates2 = asFloat(Element(CShotEffect, randomRates, uint32_t(n2)));
                    Float f2 = 2.0f * (randomRates2 * Float(at_1046f8())) / 2.1474836e+09f;
                    Member(FVector, y, frame + 0x74) = (asFloat(Member(FVector, y, frame + 0x64)) + f2 - randomRates2).bits;
                    Float randomRates3 = asFloat(Element(CShotEffect, randomRates, uint32_t(n2)));
                    Float f3 = 2.0f * (randomRates3 * Float(at_1046f8())) / 2.1474836e+09f;
                    Member(FVector, z, frame + 0x78) = (asFloat(Member(FVector, z, frame + 0x68)) + f3 - randomRates3).bits;
                    Member(FVector, w, frame + 0x7c) = Float(1.0f).bits;
                    callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->setPositionPtr, int(character.address), int(frame + 0x70));
                }
                callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->draw, int(character.address));
                if (asFloat(Element(CShotEffect, randomRates, uint32_t(n2))) >= 0.0f)
                    callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->setPositionPtr, int(character.address), int(frame + 0x60));
            }
            i++;
        }
    }
}
