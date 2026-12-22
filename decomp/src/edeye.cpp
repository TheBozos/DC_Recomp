// The town editor's eye camera: InitEyeCamera starts the view from the character's turn, EyeCamera turns it by the
// right stick (or the left one, the vertical inverted) and EdEyeCamera places the camera 10 behind the character's
// eyes (14 above its place), looking along the view; EdAGetViewAngleV and EdASetViewAngle read and set it. The
// view's pitch and yaw left guest RAM for the native world (world.h: edEyePitch, edEyeYaw); EdMoveChara reads the
// yaw, EdAGetViewAngleH returns it.
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr int16_t kSpeed = -0x7ddc, kMinusPi = -0x7dd8, kTwoPi = -0x7dd4, kPi = -0x7f50,
                          kPitchUp = -0x7e08;
    }

    // void InitEyeCamera(CCharacter *chara): the yaw its rotation's (its virtual + 0x78's) y, the pitch 0.
    DC_FUNCTION(0x169d90, "InitEyeCamera__FP10CCharacter", void, InitEyeCamera, (Pointer<CCharacter> chara))
    {
        World &w = world();
        int n = callAt<int>(Pointer<CCharacterVtbl>(chara->vtable)->getRotation, int(chara.address));
        w.edEyeYaw = *Pointer<uint32_t>(n + 4);
        w.edEyePitch = 0;
    }

    // void EyeCamera(CCamera *camera, CCharacter *chara, int right): the stick's x turns the yaw (0.02 a unit, kept
    // within -pi..pi), its y (inverted) the pitch (up to 0.65, down to -1); then EdEyeCamera.
    DC_FUNCTION(0x169dd0, "EyeCamera__FP7CCameraP10CCharacteri", void, EyeCamera, (int camera, int chara, int right))
    {
        World &w = world();
        Float lXf;
        Float f;
        if (!right)
        {
            lXf = GetLXf();
            f = -GetLYf();
        }
        else
        {
            lXf = 0.0f;
            f = -GetRYf();
        }
        if (lXf > 0.0f)
        {
            Float f2 = asFloat(w.edEyeYaw) - lXf * asFloat(*Pointer<uint32_t>(0x2a1a14));
            w.edEyeYaw = f2.bits;
            if (f2 < asFloat(*Pointer<uint32_t>(0x2a1a18)))
                w.edEyeYaw = (asFloat(w.edEyeYaw) + asFloat(*Pointer<uint32_t>(0x2a1a1c))).bits;
        }
        if (lXf < -0.0f)
        {
            Float f3 = asFloat(w.edEyeYaw) - lXf * asFloat(*Pointer<uint32_t>(0x2a1a14));
            w.edEyeYaw = f3.bits;
            if (f3 > asFloat(*Pointer<uint32_t>(0x2a18a0)))
                w.edEyeYaw = (asFloat(w.edEyeYaw) - asFloat(*Pointer<uint32_t>(0x2a1a1c))).bits;
        }
        if (f > 0.0f)
        {
            Float edEyePitch = asFloat(w.edEyePitch);
            if (edEyePitch < asFloat(*Pointer<uint32_t>(0x2a19e8)))
                w.edEyePitch = (edEyePitch + f * asFloat(*Pointer<uint32_t>(0x2a1a14))).bits;
        }
        if (f < -0.0f)
        {
            Float edEyePitch2 = asFloat(w.edEyePitch);
            if (edEyePitch2 > -1.0f)
                w.edEyePitch = (edEyePitch2 + f * asFloat(*Pointer<uint32_t>(0x2a1a14))).bits;
        }
        EdEyeCamera(camera, chara);
    }

    // void EdEyeCamera(CCamera *camera, CCharacter *chara): (0, 0, 10) turned by the pitch (x) then the yaw (y),
    // added to the character's place (its virtual + 0xA0's) 14 higher, is where the camera looks from; the place
    // (14 higher) is where it looks.
    DC_FUNCTION(0x169ff0, "EdEyeCamera__FP7CCameraP10CCharacter", void, EdEyeCamera, (int camera, Pointer<CCharacter> chara))
    {
        Frame<0xf0> frame;
        World &w = world();
        Pointer<FVector>(frame + 0x60)->x = 0;
        int n = frame + 0x64;
        Member(FVector, y, uint32_t(n)) = 0;
        int n2 = frame + 0x68;
        Member(FVector, z, uint32_t(n2)) = Float(10.0f).bits;
        Member(FVector, w, frame + 0x6c) = 0;
        sceVu0UnitMatrix(frame + 0xb0);
        sceVu0RotMatrixX(frame + 0x70, frame + 0xb0, asFloat(w.edEyePitch));
        int n3 = frame + 0x70;
        sceVu0RotMatrixY(n3, n3, asFloat(w.edEyeYaw));
        int n4 = frame + 0x60;
        sceVu0ApplyMatrix(n4, frame + 0x70, n4);
        callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->getPositionPtr, int(chara.address), int(frame + 0x50), n4);
        int n5 = frame + 0x54;
        Member(FVector, y, uint32_t(n5)) = (asFloat(Member(FVector, y, uint32_t(n5))) + 14.0f).bits;
        Pointer<FVector>(frame + 0x60)->x = (asFloat(Pointer<FVector>(frame + 0x60)->x) + asFloat(Pointer<FVector>(frame + 0x50)->x)).bits;
        Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) + asFloat(Member(FVector, y, uint32_t(n5)))).bits;
        Member(FVector, z, uint32_t(n2)) = (asFloat(Member(FVector, z, uint32_t(n2))) + asFloat(Member(FVector, z, frame + 0x58))).bits;
        CCamera_SetPos(camera, frame + 0x50);
        CCamera_SetRef(camera, frame + 0x60);
    }

    // float EdAGetViewAngleV(): the pitch.
    DC_FUNCTION(0x16a140, "EdAGetViewAngleV__Fv", Float, EdAGetViewAngleV, ())
    {
        return asFloat(world().edEyePitch);
    }

    // void EdASetViewAngle(float yaw, float pitch).
    DC_FUNCTION(0x16a150, "EdASetViewAngle__Fff", void, EdASetViewAngle, (Float yaw, Float pitch))
    {
        World &w = world();
        w.edEyeYaw = yaw.bits;
        w.edEyePitch = pitch.bits;
    }

    // float EdAGetViewAngleH(): the yaw.
    DC_FUNCTION(0x16a130, "EdAGetViewAngleH__Fv", Float, EdAGetViewAngleH, ())
    {
        return asFloat(world().edEyeYaw);
    }
}
