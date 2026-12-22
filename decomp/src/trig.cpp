// The game's table sine (Sinf: 1024 steps a turn, the table at 0x002AA010, made by CreateSinTable), not libm's
// (dc-double-libm: those stay recompiled). The table's size and steps per radian left guest RAM for the native world
// (world.h: sinSize, sinSteps); their only reader and writer are here.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {    // gp: pi/2
    }

    DC_FUNCTION(0x123e40, "Sinf__Ff", Float, Sinf, (Float a0))
    {
        bool c = a0 < 0.0f;
        uint64_t sinSteps = uint64_t(fptosi((c ? -a0 : a0) * world().sinSteps));
        int i = int(sinSteps) & 1023;
        if (int64_t(sinSteps) < 0 && i)
            i -= 1024;
        uint32_t n = SinTable[i];
        return c ? -Float::raw(n) : Float::raw(n);
    }

    // void CreateSinTable(): the table's size (1024.0) and steps per radian (from gp - 0x7F24) set, then each step's
    // sine, sinf(2 pi i / 1024) (libm, guest code; pi at gp - 0x7F50). s0 the step; the loop's head 0x123DD8.
    DC_FUNCTION(0x123db0, "CreateSinTable__Fv", void, CreateSinTable, ())
    {
        World &w = world();
        w.sinSize = 1024.0f;
        w.sinSteps = 162.97466f;
        for (int i = 0; turn(i < 1024); i++)
            SinTable[i] = sinf(3.1415927f * (2.0f * Float(i)) / w.sinSize).bits;
    }

    DC_FUNCTION(0x123f00, "Cosf__Ff", Float, Cosf, (Float a0))
    {
        return Sinf(1.5707964f + a0);
    }

    // void RotMatrixY(float m[4][4], float angle): the rotation about y (m[0][0] = m[2][2] = cos, m[2][0] = sin,
    // m[0][2] = -sin), from the unit matrix the original builds in vf1-vf3 (left there). s0 the matrix, f20 the angle
    // (saved by a 32-bit store at the frame's bottom).
    DC_FUNCTION(0x123650, "RotMatrixY__FPA4_ff", void, RotMatrixY, (Pointer<Mat4> m, Float angle))
    {
        *Pointer<Mat4>(m.address & ~15u) = Mat4{{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
        const Float cosine = Cosf(angle);
        m->row[2].z = float(cosine);
        m->row[0].x = float(cosine);
        const Float sine = Sinf(angle);
        m->row[2].x = float(sine);
        m->row[0].z = float(-sine);
    }

    // LookAtMatrixZ(float (*)[4], float *): it calls sceVu0UnitMatrix, sceVu0CopyMatrix, sceVu0Normalize,
    // sceVu0CopyVector, DistVector, MulMatrix.
    DC_FUNCTION(0x1236d0, "LookAtMatrixZ__FPA4_fPf", void, LookAtMatrixZ, (Pointer<FMatrix> matrix, Pointer<Float> delta))
    {
        Frame<0xe0> frame;
        Pointer<FMatrix> matrix2(frame + 0x40);
        Pointer<FMatrix> matrix3(frame + 0x80);
        Pointer<FVector> direction(frame + 0xc0);
        Pointer<FVector> vector(frame + 0xd0);
        sceVu0UnitMatrix(matrix3);
        sceVu0CopyMatrix(matrix2, matrix3);
        sceVu0Normalize(direction, delta);
        sceVu0CopyVector(vector, direction);
        vector->y = 0.0f;
        Float distVector = DistVector(vector);
        DistVector(vector);
        Float m20 = 0.0f;
        Float m00;
        if (0.0f == distVector)
            m00 = 1.0f;
        else
        {
            m20 = direction->x / distVector;
            m00 = direction->z / distVector;
        }
        matrix2->m11 = distVector;
        Float y = direction->y;
        matrix2->m12 = -y;
        matrix2->m21 = y;
        matrix2->m22 = distVector;
        matrix3->m00 = m00;
        matrix3->m02 = -m20;
        matrix3->m20 = m20;
        matrix3->m22 = m00;
        MulMatrix(matrix, matrix3, matrix2);
    }

    // AngleCmp(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x123b30, "AngleCmp__Ffff", int, AngleCmp, (Float a0, Float y, Float a2))
    {
        Float f = a0 - y;
        if (0.0f == f)
            return 0;
        if (f > 3.1415927f)
            f -= 6.2831855f;
        if (f < -3.1415927f)
            f += 6.2831855f;
        if (f > a2)
            return 1;
        if (f < -a2)
            return -1;
        return 0;
    }

    // AngleLimit(float): it calls fptosi.
    DC_FUNCTION(0x123be0, "AngleLimit__Ff", Float, AngleLimit, (Float stackFloat))
    {
        if (stackFloat < 3.1415927f && stackFloat > -3.1415927f)
            return stackFloat;
        Float f = stackFloat / 6.2831855f;
        fptosi(f);
        Float f2 = stackFloat - 6.2831855f * Float(fptosi(f));
        if (f2 > 3.1415927f)
            f2 -= 6.2831855f;
        if (f2 < -3.1415927f)
            f2 += 6.2831855f;
        return f2;
    }

    // rnd(): it calls rand.
    DC_FUNCTION(0x123cb0, "rnd__Fv", Float, rnd, ())
    {
        return Float(rand()) / 2.1474836e+09f;
    }

    // nrnd(): it calls rnd.
    DC_FUNCTION(0x123cf0, "nrnd__Fv", Float, nrnd, ())
    {
        Float rnd2 = rnd();
        Float rnd3 = rnd2 + rnd();
        Float rnd4 = rnd() + rnd3;
        Float rnd5 = rnd() + rnd4;
        Float rnd6 = rnd() + rnd5;
        Float rnd7 = rnd() + rnd6;
        Float rnd8 = rnd() + rnd7;
        Float rnd9 = rnd() + rnd8;
        Float rnd10 = rnd() + rnd9;
        Float rnd11 = rnd() + rnd10;
        return rnd() + (rnd() + rnd11) - 6.0f;
    }

    // CCamera::Step(int): it calls CCamera::GetDir, sceVu0Normalize, atan2f, sqrtf.
    DC_FUNCTION(0x123f30, "Step__7CCameraFi", void, CCamera_Step, (Pointer<CCamera> self, int a1))
    {
        Frame<0x60> frame;
        Pointer<FVector> dir(frame + 0x40);
        Pointer<FVector> direction(frame + 0x50);
        if (*StopCamera__7CCamera)
            return;
        if (self->speed <= 0.0f)
            self->speed = 1.0f;
        if (a1 < 0)
        {
            for (int i = 0; turn(i < 3); i++)
            {
                Pointer<CCamera>(i * 4 + self.address)->positionX = Pointer<CCamera>(i * 4 + self.address)->nextPosX;
                Pointer<CCamera>(i * 4 + self.address)->refX = Pointer<CCamera>(i * 4 + self.address)->nextRefX;
            }
        }
        else
        {
            for (int i = 0; turn(i < a1); i++)
            {
                for (int i2 = 0; turn(i2 < 3); i2++)
                {
                    Float speed2 = self->speed;
                    if (1.0f == speed2)
                    {
                        Pointer<CCamera>(i2 * 4 + self.address)->positionX = Pointer<CCamera>(i2 * 4 + self.address)->nextPosX;
                        Pointer<CCamera>(i2 * 4 + self.address)->refX = Pointer<CCamera>(i2 * 4 + self.address)->nextRefX;
                    }
                    else
                    {
                        Float f = (Pointer<CCamera>(i2 * 4 + self.address)->nextPosX - Pointer<CCamera>(i2 * 4 + self.address)->positionX) / speed2;
                        if (speed2 < 1.0f)
                            speed2 = 1.0f;
                        Float f2 = (Pointer<CCamera>(i2 * 4 + self.address)->nextRefX - Pointer<CCamera>(i2 * 4 + self.address)->refX) / speed2;
                        if (self->clampEyeStep == 1)
                        {
                            if (f > 2.0f)
                                f = 2.0f;
                            if (f < -2.0f)
                                f = -2.0f;
                        }
                        Pointer<CCamera>(i2 * 4 + self.address)->positionX += f;
                        Pointer<CCamera>(i2 * 4 + self.address)->refX += f2;
                        Float nextPosX = Pointer<CCamera>(i2 * 4 + self.address)->nextPosX;
                        Float positionX = Pointer<CCamera>(i2 * 4 + self.address)->positionX - nextPosX;
                        Float f3 = Pointer<CCamera>(i2 * 4 + self.address)->refX - Pointer<CCamera>(i2 * 4 + self.address)->nextRefX;
                        Float snapDistance = self->snapDistance;
                        if (positionX < snapDistance && positionX > -snapDistance)
                            Pointer<CCamera>(i2 * 4 + self.address)->positionX = nextPosX;
                        Float snapDistance2 = self->snapDistance;
                        if (f3 < snapDistance2 && f3 > -snapDistance2)
                            Pointer<CCamera>(i2 * 4 + self.address)->refX = Pointer<CCamera>(i2 * 4 + self.address)->nextRefX;
                    }
                }
            }
        }
        CCamera_GetDir(self, dir);
        *direction = {dir->x, 0.0f, dir->z, 0.0f};
        sceVu0Normalize(direction, direction);
        self->angleH = atan2f(-direction->x, -direction->z);
        Float x = dir->x;
        Float z = dir->z;
        Float f = sqrtf(x * x + z * z);
        self->angleV = -atan2f(dir->y, f);
    }
}
