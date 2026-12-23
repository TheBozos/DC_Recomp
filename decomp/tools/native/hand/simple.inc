//@ SetVelocity__7CObjectF11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> value)
        self->velocity = *value;

//@ GetVelocity__7CObjectFP11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> out)
        *out = self->velocity;

//@ SetAcceleration__7CObjectF11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> value)
        self->acceleration = *value;

//@ GetAcceleration__7CObjectFP11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> out)
        *out = self->acceleration;

//@ SetGravity__7CObjectF11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> value)
        self->gravity = *value;

//@ GetGravity__7CObjectFP11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> out)
        *out = self->gravity;

//@ SetMoment__7CObjectF11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> value)
        self->moment = *value;

//@ GetMoment__7CObjectFP11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> out)
        *out = self->moment;

//@ SetRotation__7CObjectF11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> value)
        self->rotation = *value;

//@ GetRotation__7CObjectFP11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> out)
        *out = self->rotation;

//@ SetRotVelocity__7CObjectF11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> value)
        self->rotVelocity = *value;

//@ GetRotVelocity__7CObjectFP11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> out)
        *out = self->rotVelocity;

//@ SetRotAcceleration__7CObjectF11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> value)
        self->rotAcceleration = *value;

//@ GetRotAcceleration__7CObjectFP11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> out)
        *out = self->rotAcceleration;

//@ SetPosition__7CObjectF11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> value)
        self->position.x = value->x;
        self->position.y = value->y;
        self->position.z = value->z;

//@ SetRotation__7CObjectFPf void (Pointer<decomp::CObject> self, Pointer<Float> xyz)
        self->rotation.x = xyz[0];
        self->rotation.y = xyz[1];
        self->rotation.z = xyz[2];

//@ GetRotation__7CObjectFPf void (Pointer<decomp::CObject> self, Pointer<Float> xyz)
        xyz[0] = self->rotation.x;
        xyz[1] = self->rotation.y;
        xyz[2] = self->rotation.z;

//@ SetScale__7CObjectFPf void (Pointer<decomp::CObject> self, Pointer<Float> xyz)
        self->scale.x = xyz[0];
        self->scale.y = xyz[1];
        self->scale.z = xyz[2];

//@ GetScale__7CObjectFPf void (Pointer<decomp::CObject> self, Pointer<Float> xyz)
        xyz[0] = self->scale.x;
        xyz[1] = self->scale.y;
        xyz[2] = self->scale.z;

//@ GetPosition__7CObjectFP11CVector3<f> void (Pointer<decomp::CObject> self, Pointer<FVector> out)
        out->x = self->position.x;
        out->y = self->position.y;
        out->z = self->position.z;

//@ __as__7CObjectFRC7CObject void (Pointer<decomp::CObject> self, Pointer<decomp::CObject> from)
        self->mass = from->mass;
        self->position = from->position;
        self->velocity = from->velocity;
        self->acceleration = from->acceleration;
        self->gravity = from->gravity;
        self->moment = from->moment;
        self->rotation = from->rotation;
        self->rotVelocity = from->rotVelocity;
        self->rotAcceleration = from->rotAcceleration;
        self->scale = from->scale;

//@ Initialize__7CObjectFf void (Pointer<decomp::CObject> self, Float mass)
        // The original copies a CVector3 (0, 0, 0) whose w it never set: the word its stack held.
        Frame<0x10> frame;
        const FVector zero{0.0f, 0.0f, 0.0f, *Pointer<Float>(frame + 0xc)};
        self->mass = mass;
        self->moment.x = self->moment.y = self->moment.z = 1.0f;
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
        self->position.x = self->position.y = self->position.z = 0.0f;
        self->gravity = self->acceleration = self->velocity = zero;
        self->rotAcceleration = self->rotVelocity = self->rotation = zero;

//@ SetPosition__6CFrameFfff void (Pointer<decomp::CFrame> self, Float x, Float y, Float z)
        self->touched = 1;
        if (self->posX == x && self->posY == y && self->posZ == z)
            return;
        self->posX = x;
        self->posY = y;
        self->posZ = z;
        self->matrixValid = 0;

//@ SetPosition__6CFrameFPf void (Pointer<decomp::CFrame> self, Pointer<Float> xyz)
        self->touched = 1;
        if (self->posX == xyz[0] && self->posY == xyz[1] && self->posZ == xyz[2])
            return;
        self->posX = xyz[0];
        self->posY = xyz[1];
        self->posZ = xyz[2];
        self->matrixValid = 0;

//@ SetScale__6CFrameFfff void (Pointer<decomp::CFrame> self, Float x, Float y, Float z)
        if (self->scaleX == x && self->scaleY == y && self->scaleZ == z)
            return;
        self->scaleX = x;
        self->scaleY = y;
        self->scaleZ = z;
        self->matrixValid = 0;

//@ SetScale__6CFrameFPf void (Pointer<decomp::CFrame> self, Pointer<Float> xyz)
        if (self->scaleX == xyz[0] && self->scaleY == xyz[1] && self->scaleZ == xyz[2])
            return;
        self->scaleX = xyz[0];
        self->scaleY = xyz[1];
        self->scaleZ = xyz[2];
        self->matrixValid = 0;

//@ SetRotation__6CFrameFfff void (Pointer<decomp::CFrame> self, Float x, Float y, Float z)
        self->touched = 1;
        self->noRotation = 0;
        self->word23C = 0;
        if (self->rotX == x && self->rotY == y && self->rotZ == z)
            return;
        self->rotX = x;
        self->rotY = y;
        self->rotZ = z;
        self->matrixValid = 0;
        self->rotType |= 1;

//@ GetRotation__6CFrameFPf void (Pointer<decomp::CFrame> self, Pointer<Float> out)
        if (self->noRotation)
        {
            for (int i = 0; i < 4; ++i)
                out[i] = 0.0f;
        }
        else
        {
            sceVu0CopyVector(out, AddressOf(self, rotX));
        }

//@ GetInverseMatrix__6CFrameFv int (Pointer<decomp::CFrame> self)
        Local<FMatrix> world;
        CFrame_GetLWMatrix(self, &world);
        const Pointer<FMatrix> inverse(self.address + 0x190);
        sceVu0InversMatrix(inverse, &world);
        return int(inverse.address);

//@ GetWorldPosition__6CFrameFPfPf void (Pointer<decomp::CFrame> self, Pointer<FVector> out, Pointer<FVector> local)
        Local<FMatrix> world;
        local->w = 1.0f;
        CFrame_GetLWMatrix(self, &world);
        sceVu0ApplyMatrix(out, &world, local);

//@ SetTransMatrix__6CFrameFPf void (Pointer<decomp::CFrame> self, Address quaternion)
        self->matrixValid = 0;
        const Pointer<FMatrix> local(self.address + 0x1d0);
        const Pointer<FVector> translation = AddressOf(local, m30).as<FVector>();
        const FVector kept = *translation;
        QuatToMat(quaternion, local);
        *translation = kept;

//@ SetPos__7CCameraFP6CFramefff void (Pointer<decomp::CCamera> self, Address, Float x, Float y, Float z)
        const FVector position{x, y, z, 1.0f};
        *AddressOf(self, positionX).as<FVector>() = position;
        *AddressOf(self, nextPosX).as<FVector>() = position;

//@ SetPos__7CCameraFPf void (Pointer<decomp::CCamera> self, Pointer<Float> xyz)
        CCamera_SetPos2(self, nullptr, xyz[0], xyz[1], xyz[2]);

//@ GetDir__7CCameraFPf void (Pointer<decomp::CCamera> self, Pointer<Float> dir)
        dir[0] = self->refX - self->positionX;
        dir[1] = self->refY - self->positionY;
        dir[2] = self->refZ - self->positionZ;

//@ GetRef__7CCameraFPf void (Pointer<decomp::CCamera> self, Pointer<Float> out)
        sceVu0CopyVector(out, AddressOf(self, refX));

//@ CommandNORMAL__FPPv void (Pointer<Pointer<Float>> args)
        *Pointer<Float>(get(world().clothCloth.address) + 0x58) = *args[0];

//@ CommandFOLLOW__FPPv void (Pointer<Pointer<Float>> args)
        *Pointer<Float>(get(world().clothCloth.address) + 0xd0) = *args[0];
        *Pointer<Float>(get(world().clothCloth.address) + 0xd4) = *args[1];
        *Pointer<Float>(get(world().clothCloth.address) + 0xd8) = *args[2];

//@ CommandK__FPPv void (Pointer<Pointer<Float>> args)
        *Pointer<Float>(get(world().clothCloth.address) + 0xe0) = *args[0];
        *Pointer<Float>(get(world().clothCloth.address) + 0xe4) = *args[1];
        *Pointer<Float>(get(world().clothCloth.address) + 0xe8) = *args[2];

//@ CommandWINDEFFECT__FPPv void (Pointer<Pointer<Float>> args)
        *Pointer<Float>(get(world().clothCloth.address) + 0x54) = *args[0];

//@ CommandGRAVITY__FPPv void (Pointer<Pointer<Float>> args)
        *Pointer<Float>(get(world().clothCloth.address) + 0xc0) = *args[0];
        *Pointer<Float>(get(world().clothCloth.address) + 0xc4) = *args[1];
        *Pointer<Float>(get(world().clothCloth.address) + 0xc8) = *args[2];

//@ push__10CRunScriptF12RS_STACKDATA void (Pointer<decomp::CRunScript> self, uint64_t data)
        CRunScript_check_stack(self);
        const Pointer<uint64_t> slot(self->stackTop.address);
        self->stackTop = self->stackTop + 1;
        *slot = data;

//@ pop__10CRunScriptFv void (Pointer<ScriptStackData> result, Pointer<decomp::CRunScript> self)
        self->stackTop = self->stackTop - 1;
        *result = *self->stackTop;
