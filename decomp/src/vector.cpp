// The game's vector code: BozoEngine's shared library routines answer libvu0 and the game's vector helpers
// (0x122ff0-0x123800 in SCUS_971.11; decomp/src/shared.cpp). Left here: CFrame::PickUpNearPoly (recursive through
// DC's own Call hooks, it matches nothing elsewhere), and inverseMatrix (vector.h), libvu0's inverse as the game's own
// routines inline it.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

namespace dc::game
{
    using namespace decomp;

    // CFrame::PickUpNearPoly(CCPoly *, const CBoxVu0 &): it calls CFrame::GetLWMatrix, CFrame::GetInverseMatrix,
    // ApplyMatrixN, VectorMaxMin, pre_trance_normal, trance_normal, CFrame::PickUpNearPoly.
    DC_FUNCTION(0x12a390, "PickUpNearPoly__6CFrameFP6CCPolyRC7CBoxVu0", int, CFrame_PickUpNearPoly, (Pointer<CFrame> self, int a1, int boxCorners))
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
        Pointer<FMatrix> lWMatrix(frame + 0x1c0);
        Pointer<FVector> vector12(frame + 0x200);
        Pointer<FVector> vector13(frame + 0x210);
        int i = a1;
        int i2 = 0;
        int collisionFlags = self->collisionFlags.address;
        int n;
        if (collisionFlags == 4)
            n = 0;
        else
        {
            if (self->collision && collisionFlags & 1)
            {
                CFrame_GetLWMatrix(self, lWMatrix);
                Pointer<FMatrix> inverseMatrix(CFrame_GetInverseMatrix(self));
                *Pointer<Quad>(frame + 0x1a0) = *Pointer<Quad>(boxCorners + 16);
                *Pointer<Quad>(frame + 0x1b0) = *Pointer<Quad>(boxCorners);
                for (int corner = 0; turn(corner < 8); corner++)
                {
                    pickUpNearPolyFrame->corners[corner].w = 1.0f;
                    pickUpNearPolyFrame->corners[corner].x = Pointer<PickUpNearPolyFrame>(((corner & 1) << 4) + bytes.address)->box.maxX;
                    pickUpNearPolyFrame->corners[corner].y = Pointer<PickUpNearPolyFrame>((((corner & 2) != 0) << 4) + bytes.address)->box.maxY;
                    pickUpNearPolyFrame->corners[corner].z = Pointer<PickUpNearPolyFrame>((((corner & 4) != 0) << 4) + bytes.address)->box.maxZ;
                }
                ApplyMatrixN(matrix2, inverseMatrix, matrix, 8);
                VectorMaxMin3(vector8, vector9, matrix2, vector, vector2, vector3);
                VectorMaxMin3(vector10, vector11, vector4, vector5, vector6, vector7);
                VectorMaxMin3(vector12, vector13, vector8, vector10, vector9, vector11);
                Pointer<CCollision> collision = self->collision;
                i2 = callAt<int>(collision->vtable[7], collision, a1, vector12, vector10, vector9, vector11);
                i = a1;
                pre_trance_normal(lWMatrix);
                int i3 = 0;
                while (turn(i3 < i2))
                {
                    trance_normal(i, i + 16, i + 32, i + 48);
                    i3++;
                    i += 80;
                }
            }
            if (!(self->collisionFlags.address & 2))
            {
                for (Pointer<CFrame> child = self->child; turn(child); child = child->brother)
                {
                    if (!(self->collisionFlags.address & 4))
                    {
                        i2 += CFrame_PickUpNearPoly(child, i, boxCorners);
                        i = a1 + i2 * 80;
                    }
                }
            }
            n = i2;
        }
        return n;
    }
}
