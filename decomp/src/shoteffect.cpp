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
        Pointer<FVector> out(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        if (!self->shotData)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, self->textureGroup);
        for (int chara2 = 0; turn(chara2 < 8); chara2++)
        {
            if (self->partOn[chara2])
            {
                self->charas[chara2].vtable->step(AddressOf(self, charas[chara2]));
                if (self->randomRates[chara2] >= 0.0f)
                {
                    self->charas[chara2].vtable->getPositionPtr(AddressOf(self, charas[chara2]), out);
                    Float randomRates = self->randomRates[chara2];
                    Float f = 2.0f * (randomRates * Float(rand())) / 2.1474836e+09f;
                    vector->x = out->x + f - randomRates;
                    Float randomRates2 = self->randomRates[chara2];
                    Float f2 = 2.0f * (randomRates2 * Float(rand())) / 2.1474836e+09f;
                    vector->y = out->y + f2 - randomRates2;
                    Float randomRates3 = self->randomRates[chara2];
                    Float f3 = 2.0f * (randomRates3 * Float(rand())) / 2.1474836e+09f;
                    vector->z = out->z + f3 - randomRates3;
                    vector->w = 1.0f;
                    self->charas[chara2].vtable->setPositionPtr(AddressOf(self, charas[chara2]), vector);
                }
                self->charas[chara2].vtable->draw(AddressOf(self, charas[chara2]));
                if (self->randomRates[chara2] >= 0.0f)
                    self->charas[chara2].vtable->setPositionPtr(AddressOf(self, charas[chara2]), out);
            }
        }
    }
}
