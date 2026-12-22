// CSHOT_EFFECT::Draw: a weapon shot's effect drawn in the dungeon (its sprites, set3DSprite, and the GS alpha and Z
// registers set in the draw packet: GS packets the original writes in RAM).
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // void CSHOT_EFFECT::Draw(): the shot's sprites drawn.
    DC_FUNCTION(0x1abf20, "Draw__12CSHOT_EFFECTFv", void, CSHOT_EFFECT_Draw, (Pointer<CShotEffect> self))
    {
        Frame<0x80> frame;
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        if (!self->shotData)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, self->textureGroup);
        for (int i = 0; turn(i < 8); i++)
        {
            if (self->partOn[i])
            {
                callAt<void>(self->charas[i].vtable->step, int(AddressOf(self, charas[i]).address));
                if (self->randomRates[i] >= 0.0f)
                {
                    callAt<void>(self->charas[i].vtable->getPositionPtr, int(AddressOf(self, charas[i]).address), int(vector.address));
                    Float randomRates = self->randomRates[i];
                    Float f2 = 2.0f * (randomRates * Float(rand())) / 2.1474836e+09f;
                    vector2->x = vector->x + f2 - randomRates;
                    Float randomRates2 = self->randomRates[i];
                    Float f3 = 2.0f * (randomRates2 * Float(rand())) / 2.1474836e+09f;
                    vector2->y = vector->y + f3 - randomRates2;
                    Float randomRates3 = self->randomRates[i];
                    Float f4 = 2.0f * (randomRates3 * Float(rand())) / 2.1474836e+09f;
                    vector2->z = vector->z + f4 - randomRates3;
                    vector2->w = 1.0f;
                    callAt<void>(self->charas[i].vtable->setPositionPtr, int(AddressOf(self, charas[i]).address), int(vector2.address));
                }
                callAt<void>(self->charas[i].vtable->draw, int(AddressOf(self, charas[i]).address));
                if (self->randomRates[i] >= 0.0f)
                    callAt<void>(self->charas[i].vtable->setPositionPtr, int(AddressOf(self, charas[i]).address), int(vector.address));
            }
        }
    }
}
