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
        Pointer<FVector> position(frame + 0x60);
        Pointer<FVector> position2(frame + 0x70);
        if (!self->shotData)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, self->textureGroup);
        for (int chara = 0; turn(chara < 8); chara++)
        {
            if (self->partOn[chara])
            {
                self->charas[chara].vtable->step(AddressOf(self, charas[chara]));
                if (self->randomRates[chara] >= 0.0f)
                {
                    self->charas[chara].vtable->getPositionPtr(AddressOf(self, charas[chara]), position);
                    Float randomRates = self->randomRates[chara];
                    Float shake = 2.0f * (randomRates * Float(rand())) / 2.1474836e+09f;
                    position2->x = position->x + shake - randomRates;
                    randomRates = self->randomRates[chara];
                    shake = 2.0f * (randomRates * Float(rand())) / 2.1474836e+09f;
                    position2->y = position->y + shake - randomRates;
                    randomRates = self->randomRates[chara];
                    shake = 2.0f * (randomRates * Float(rand())) / 2.1474836e+09f;
                    position2->z = position->z + shake - randomRates;
                    position2->w = 1.0f;
                    self->charas[chara].vtable->setPositionPtr(AddressOf(self, charas[chara]), position2);
                }
                self->charas[chara].vtable->draw(AddressOf(self, charas[chara]));
                if (self->randomRates[chara] >= 0.0f)
                    self->charas[chara].vtable->setPositionPtr(AddressOf(self, charas[chara]), position);
            }
        }
    }
}
