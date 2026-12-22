// The game's vector code: BozoEngine's shared library routines answer libvu0 and the game's vector helpers
// (0x122ff0-0x123800 in SCUS_971.11; decomp/src/shared.cpp). Left here: CFrame::PickUpNearPoly (recursive through
// DC's own Call hooks, it matches nothing elsewhere), and inverseMatrix (vector.h), libvu0's inverse as the game's own
// routines inline it.
#include "vector.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        // libvu0's 4x4 transposition through the MMI (pextlw, pextuw, pcpyld, pcpyud on a0's rows in t0-t3, the
        // interleaved halves in t4-t7): what it leaves in t0-t7, given the four rows it read.
        Mat4 transposeLeaving(const Call &call, const Mat4 &m, bool lastRow)
        {
            const Mat4 t{{{m.row[0].x, m.row[1].x, m.row[2].x, m.row[3].x},
                          {m.row[0].y, m.row[1].y, m.row[2].y, m.row[3].y},
                          {m.row[0].z, m.row[1].z, m.row[2].z, m.row[3].z},
                          {m.row[0].w, m.row[1].w, m.row[2].w, m.row[3].w}}};
            const Vec4 low01{m.row[0].x, m.row[1].x, m.row[0].y, m.row[1].y}, high01{m.row[0].z, m.row[1].z, m.row[0].w, m.row[1].w};
            const Vec4 low23{m.row[2].x, m.row[3].x, m.row[2].y, m.row[3].y}, high23{m.row[2].z, m.row[3].z, m.row[2].w, m.row[3].w};
            for (int i = 0; i < 3; ++i)
                call.leaveQuad(8 + i, &t.row[i]);
            if (lastRow)
                call.leaveQuad(11, &t.row[3]);
            else
                call.leaveQuad(11, &m.row[3]);
            call.leaveQuad(12, &low01), call.leaveQuad(13, &high01), call.leaveQuad(14, &low23), call.leaveQuad(15, &high23);
            return t;
        }
    }

    void inverseMatrix(const Call &call, uint32_t outAddress, uint32_t mAddress)
    {
        Mat4 m = *Ptr<Mat4>{call.ram, mAddress & ~15u};
        const Vec4 t = m.row[3];
        m.row[3] = {0.0f, 0.0f, 0.0f, t.w};
        const Mat4 r = transposeLeaving(call, m, false);
        Vec4 last;
        for (int i = 0; i < 3; ++i)
            last[i] = vu::sub(0.0f, vu::madd(vu::madd(vu::mul(r.row[0][i], t.x), r.row[1][i], t.y), r.row[2][i], t.z));
        last.w = t.w;
        Mat4 &out = *Ptr<Mat4>{call.ram, outAddress & ~15u};
        out.row[0] = r.row[0], out.row[1] = r.row[1], out.row[2] = r.row[2], out.row[3] = last;
    }

    // CFrame::PickUpNearPoly(CCPoly *, const CBoxVu0 &): it calls CFrame::GetLWMatrix, CFrame::GetInverseMatrix,
    // ApplyMatrixN, VectorMaxMin, pre_trance_normal, trance_normal, CFrame::PickUpNearPoly.
    DC_FUNCTION(0x12a390, "PickUpNearPoly__6CFrameFP6CCPolyRC7CBoxVu0", int, CFrame_PickUpNearPoly, (Pointer<CFrame> self, int a1, int a2))
    {
        Frame<0x220> frame;
        Pointer<PickUpNearPolyFrame> pickUpNearPolyFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<FMatrix> matrix(frame + 0x60);
        Pointer<FMatrix> matrix2(frame + 0xe0);
        Pointer<FVector> vector(frame + 0xf0);
        Pointer<FVector> vector2(frame + 0x100);
        Pointer<FVector> vector3(frame + 0x110);
        Pointer<FVector> vector4(frame + 0x120);
        Pointer<FVector> vector5(frame + 0x130);
        Pointer<FVector> vector6(frame + 0x140);
        Pointer<FVector> vector7(frame + 0x150);
        Pointer<FVector> vector8(frame + 0x160);
        Pointer<FVector> vector9(frame + 0x170);
        Pointer<FVector> vector10(frame + 0x180);
        Pointer<FVector> vector11(frame + 0x190);
        Pointer<FMatrix> matrix3(frame + 0x1c0);
        Pointer<FVector> vector12(frame + 0x200);
        Pointer<FVector> vector13(frame + 0x210);
        int i = a1;
        int i2 = 0;
        int collisionFlags = self->collisionFlags;
        int n;
        if (collisionFlags == 4)
            n = 0;
        else
        {
            if (self->collision && collisionFlags & 1)
            {
                CFrame_GetLWMatrix(self, matrix3);
                int inverseMatrix = CFrame_GetInverseMatrix(self);
                *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(a2 + 16);
                *Pointer<Quad>(frame + 0x1b0) = *Pointer<Quad>(a2);
                for (int i3 = 0; turn(i3 < 8); i3++)
                {
                    pickUpNearPolyFrame->corners[i3].w = 1.0f;
                    pickUpNearPolyFrame->corners[i3].x = Pointer<PickUpNearPolyFrame>(((i3 & 1) << 4) + bytes.address)->box.maxX;
                    pickUpNearPolyFrame->corners[i3].y = Pointer<PickUpNearPolyFrame>((((i3 & 2) != 0) << 4) + bytes.address)->box.maxY;
                    pickUpNearPolyFrame->corners[i3].z = Pointer<PickUpNearPolyFrame>((((i3 & 4) != 0) << 4) + bytes.address)->box.maxZ;
                }
                ApplyMatrixN(matrix2, inverseMatrix, matrix, 8);
                VectorMaxMin3(vector8, vector9, matrix2, vector, vector2, vector3);
                VectorMaxMin3(vector10, vector11, vector4, vector5, vector6, vector7);
                VectorMaxMin3(vector12, vector13, vector8, vector10, vector9, vector11);
                Pointer<CCollision> collision = self->collision;
                i2 = callAt<int>(*Pointer<uint32_t>(collision->vtable + 28), collision, a1, vector12, vector10, vector9, vector11);
                i = a1;
                pre_trance_normal(matrix3);
                int i3 = 0;
                while (turn(i3 < i2))
                {
                    trance_normal(i, i + 16, i + 32, i + 48);
                    i3++;
                    i += 80;
                }
            }
            if (!(self->collisionFlags & 2))
            {
                for (Pointer<CFrame> child = self->child; turn(child); child = child->brother)
                {
                    if (!(self->collisionFlags & 4))
                    {
                        i2 += CFrame_PickUpNearPoly(child, i, a2);
                        i = a1 + i2 * 80;
                    }
                }
            }
            n = i2;
        }
        return n;
    }
}
