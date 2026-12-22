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
        uint64_t fptosi2 = uint64_t(fptosi((c ? -a0 : a0) * world().sinSteps));
        int i = int(fptosi2) & 1023;
        if (int64_t(fptosi2) < 0 && i)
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
    DC_FUNCTION(0x1236d0, "LookAtMatrixZ__FPA4_fPf", void, LookAtMatrixZ, (int a0, int a1))
    {
        Frame<0xe0> frame;
        Pointer<FMatrix> matrix(frame + 0x40);
        Pointer<FMatrix> matrix2(frame + 0x80);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FVector> vector2(frame + 0xd0);
        sceVu0UnitMatrix(matrix2.address);
        sceVu0CopyMatrix(matrix.address, matrix2.address);
        sceVu0Normalize(vector.address, a1);
        sceVu0CopyVector(vector2.address, vector.address);
        vector2->y = 0.0f;
        Float distVector = DistVector(vector2);
        DistVector(vector2);
        Float f2 = 0.0f;
        Float f3;
        if (0.0f == distVector)
            f3 = 1.0f;
        else
        {
            f2 = vector->x / distVector;
            f3 = vector->z / distVector;
        }
        matrix->m11 = distVector;
        Float y4 = vector->y;
        matrix->m12 = -y4;
        matrix->m21 = y4;
        matrix->m22 = distVector;
        matrix2->m00 = f3;
        matrix2->m02 = -f2;
        matrix2->m20 = f2;
        matrix2->m22 = f3;
        MulMatrix(a0, matrix2, matrix);
    }

    // AngleCmp(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x123b30, "AngleCmp__Ffff", int, AngleCmp, (Float a0, Float a1, Float a2))
    {
        Float f2 = a0 - a1;
        if (0.0f == f2)
            return 0;
        if (f2 > 3.1415927f)
            f2 -= 6.2831855f;
        if (f2 < -3.1415927f)
            f2 += 6.2831855f;
        if (f2 > a2)
            return 1;
        if (f2 < -a2)
            return -1;
        return 0;
    }

    // AngleLimit(float): it calls fptosi.
    DC_FUNCTION(0x123be0, "AngleLimit__Ff", Float, AngleLimit, (Float a0))
    {
        if (a0 < 3.1415927f && a0 > -3.1415927f)
            return a0;
        Float f2 = a0 / 6.2831855f;
        fptosi(f2);
        Float f3 = a0 - 6.2831855f * Float(fptosi(f2));
        if (f3 > 3.1415927f)
            f3 -= 6.2831855f;
        if (f3 < -3.1415927f)
            f3 += 6.2831855f;
        return f3;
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
        Float f2 = rnd2 + rnd();
        Float f3 = rnd() + f2;
        Float f4 = rnd() + f3;
        Float f5 = rnd() + f4;
        Float f6 = rnd() + f5;
        Float f7 = rnd() + f6;
        Float f8 = rnd() + f7;
        Float f9 = rnd() + f8;
        Float f10 = rnd() + f9;
        return rnd() + (rnd() + f10) - 6.0f;
    }

    // CCamera::Step(int): it calls CCamera::GetDir, sceVu0Normalize, atan2f, sqrtf.
    DC_FUNCTION(0x123f30, "Step__7CCameraFi", void, CCamera_Step, (Pointer<decomp::CCamera> self, int a1))
    {
        Frame<0x60> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        if (*StopCamera__7CCamera)
            return;
        if (self->speed <= 0.0f)
            self->speed = 1.0f;
        if (a1 < 0)
        {
            for (int i = 0; turn(i < 3); i++)
            {
                Pointer<decomp::CCamera>(i * 4 + self.address)->positionX = Pointer<decomp::CCamera>(i * 4 + self.address)->nextPosX;
                Pointer<decomp::CCamera>(i * 4 + self.address)->refX = Pointer<decomp::CCamera>(i * 4 + self.address)->nextRefX;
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
                        Pointer<decomp::CCamera>(i2 * 4 + self.address)->positionX = Pointer<decomp::CCamera>(i2 * 4 + self.address)->nextPosX;
                        Pointer<decomp::CCamera>(i2 * 4 + self.address)->refX = Pointer<decomp::CCamera>(i2 * 4 + self.address)->nextRefX;
                    }
                    else
                    {
                        Float f2 = (Pointer<decomp::CCamera>(i2 * 4 + self.address)->nextPosX - Pointer<decomp::CCamera>(i2 * 4 + self.address)->positionX) / speed2;
                        if (speed2 < 1.0f)
                            speed2 = 1.0f;
                        Float f3 = (Pointer<decomp::CCamera>(i2 * 4 + self.address)->nextRefX - Pointer<decomp::CCamera>(i2 * 4 + self.address)->refX) / speed2;
                        if (self->clampEyeStep == 1)
                        {
                            if (f2 > 2.0f)
                                f2 = 2.0f;
                            if (f2 < -2.0f)
                                f2 = -2.0f;
                        }
                        Pointer<decomp::CCamera>(i2 * 4 + self.address)->positionX += f2;
                        Pointer<decomp::CCamera>(i2 * 4 + self.address)->refX += f3;
                        Float nextPosX = Pointer<decomp::CCamera>(i2 * 4 + self.address)->nextPosX;
                        Float f4 = Pointer<decomp::CCamera>(i2 * 4 + self.address)->positionX - nextPosX;
                        Float f5 = Pointer<decomp::CCamera>(i2 * 4 + self.address)->refX - Pointer<decomp::CCamera>(i2 * 4 + self.address)->nextRefX;
                        Float snapDistance = self->snapDistance;
                        if (f4 < snapDistance && f4 > -snapDistance)
                            Pointer<decomp::CCamera>(i2 * 4 + self.address)->positionX = nextPosX;
                        Float snapDistance2 = self->snapDistance;
                        if (f5 < snapDistance2 && f5 > -snapDistance2)
                            Pointer<decomp::CCamera>(i2 * 4 + self.address)->refX = Pointer<decomp::CCamera>(i2 * 4 + self.address)->nextRefX;
                    }
                }
            }
        }
        CCamera_GetDir(self, vector);
        vector2->x = vector->x;
        vector2->y = 0.0f;
        vector2->z = vector->z;
        vector2->w = 0.0f;
        sceVu0Normalize(vector2.address, vector2.address);
        self->angleH = atan2f(-vector2->x, -vector2->z);
        Float x4 = vector->x;
        Float z = vector->z;
        Float sqrtf2 = sqrtf(x4 * x4 + z * z);
        self->angleV = -atan2f(vector->y, sqrtf2);
    }
}
