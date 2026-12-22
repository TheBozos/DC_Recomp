// The town editor's eye camera: InitEyeCamera starts the view from the character's turn, EyeCamera turns it by the
// right stick (or the left one, the vertical inverted) and EdEyeCamera places the camera 10 behind the character's
// eyes (14 above its place), looking along the view; EdAGetViewAngleV and EdASetViewAngle read and set it. The
// view's pitch and yaw left guest RAM for the native world (world.h: edEyePitch, edEyeYaw); EdMoveChara reads the
// yaw, EdAGetViewAngleH returns it.
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // void InitEyeCamera(CCharacter *chara): the yaw its rotation's (its virtual + 0x78's) y, the pitch 0.
    DC_FUNCTION(0x169d90, "InitEyeCamera__FP10CCharacter", void, InitEyeCamera, (Pointer<CCharacter> chara2))
    {
        World &w = world();
        int n = callAt<int>(chara2->vtable->getRotation, int(chara2.address));
        w.edEyeYaw.bits = *Pointer<uint32_t>(n + 4);
        w.edEyePitch = 0.0f;
    }

    // void EyeCamera(CCamera *camera, CCharacter *chara, int right): the stick's x turns the yaw (0.02 a unit, kept
    // within -pi..pi), its y (inverted) the pitch (up to 0.65, down to -1); then EdEyeCamera.
    DC_FUNCTION(0x169dd0, "EyeCamera__FP7CCameraP10CCharacteri", void, EyeCamera, (int camera2, int chara2, int right))
    {
        World &w = world();
        Float lXf;
        Float f2;
        if (!right)
        {
            lXf = GetLXf();
            f2 = -GetLYf();
        }
        else
        {
            lXf = 0.0f;
            f2 = -GetRYf();
        }
        if (lXf > 0.0f)
        {
            Float f3 = w.edEyeYaw - lXf * 0.02f;
            w.edEyeYaw = f3;
            if (f3 < -3.1415927f)
                w.edEyeYaw += 6.2831855f;
        }
        if (lXf < -0.0f)
        {
            Float f3 = w.edEyeYaw - lXf * 0.02f;
            w.edEyeYaw = f3;
            if (f3 > 3.1415927f)
                w.edEyeYaw -= 6.2831855f;
        }
        if (f2 > 0.0f)
        {
            Float edEyePitch = w.edEyePitch;
            if (edEyePitch < 0.65f)
                w.edEyePitch = edEyePitch + f2 * 0.02f;
        }
        if (f2 < -0.0f)
        {
            Float edEyePitch = w.edEyePitch;
            if (edEyePitch > -1.0f)
                w.edEyePitch = edEyePitch + f2 * 0.02f;
        }
        EdEyeCamera(camera2, chara2);
    }

    // void EdEyeCamera(CCamera *camera, CCharacter *chara): (0, 0, 10) turned by the pitch (x) then the yaw (y),
    // added to the character's place (its virtual + 0xA0's) 14 higher, is where the camera looks from; the place
    // (14 higher) is where it looks.
    DC_FUNCTION(0x169ff0, "EdEyeCamera__FP7CCameraP10CCharacter", void, EdEyeCamera, (int camera2, Pointer<CCharacter> chara2))
    {
        Frame<0xf0> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        World &w = world();
        vector2->x = 0.0f;
        vector2->y = 0.0f;
        vector2->z = 10.0f;
        vector2->w = 0.0f;
        sceVu0UnitMatrix(frame + 0xb0);
        sceVu0RotMatrixX(frame + 0x70, frame + 0xb0, w.edEyePitch);
        sceVu0RotMatrixY(frame + 0x70, frame + 0x70, w.edEyeYaw);
        sceVu0ApplyMatrix(vector2.address, frame + 0x70, vector2.address);
        callAt<void>(chara2->vtable->getPositionPtr, int(chara2.address), int(vector.address), int(vector2.address));
        vector->y += 14.0f;
        vector2->x += vector->x;
        vector2->y += vector->y;
        vector2->z += vector->z;
        CCamera_SetPos(camera2, vector);
        CCamera_SetRef(camera2, vector2);
    }

    // float EdAGetViewAngleV(): the pitch.
    DC_FUNCTION(0x16a140, "EdAGetViewAngleV__Fv", Float, EdAGetViewAngleV, ())
    {
        return world().edEyePitch;
    }

    // void EdASetViewAngle(float yaw, float pitch).
    DC_FUNCTION(0x16a150, "EdASetViewAngle__Fff", void, EdASetViewAngle, (Float yaw, Float pitch))
    {
        World &w = world();
        w.edEyeYaw = yaw;
        w.edEyePitch = pitch;
    }

    // float EdAGetViewAngleH(): the yaw.
    DC_FUNCTION(0x16a130, "EdAGetViewAngleH__Fv", Float, EdAGetViewAngleH, ())
    {
        return world().edEyeYaw;
    }
}
