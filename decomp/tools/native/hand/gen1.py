# makes hand/simple.cpp: the small vector routines
o = []


def f(sym, ret, ps, body):
    o.append(f'//@ {sym} {ret} ({ps})\n' + body.strip('\n') + '\n')


S = 'Pointer<CObject> self'
for n, m in (('Velocity', 'velocity'), ('Acceleration', 'acceleration'), ('Gravity', 'gravity'), ('Moment', 'moment'), ('Rotation', 'rotation'),
             ('RotVelocity', 'rotVelocity'), ('RotAcceleration', 'rotAcceleration')):
    f(f'Set{n}__7CObjectF11CVector3<f>', 'void', f'{S}, Pointer<Vec4> value', f'        self->{m} = *value;')
    f(f'Get{n}__7CObjectFP11CVector3<f>', 'void', f'{S}, Pointer<Vec4> out', f'        *out = self->{m};')
f('SetPosition__7CObjectF11CVector3<f>', 'void', f'{S}, Pointer<Vec4> value', ''.join(f'        self->position.{c} = value->{c};\n' for c in 'xyz'))
for n in ('Rotation', 'Scale'):
    m = n.lower()
    f(f'Set{n}__7CObjectFPf', 'void', f'{S}, Pointer<float> xyz', ''.join(f'        self->{m}.{c} = xyz[{i}];\n' for i, c in enumerate('xyz')))
    f(f'Get{n}__7CObjectFPf', 'void', f'{S}, Pointer<float> xyz', ''.join(f'        xyz[{i}] = self->{m}.{c};\n' for i, c in enumerate('xyz')))
f('GetPosition__7CObjectFP11CVector3<f>', 'void', f'{S}, Pointer<Vec4> out', ''.join(f'        out->{c} = self->position.{c};\n' for c in 'xyz'))
f('__as__7CObjectFRC7CObject', 'void', f'{S}, Pointer<CObject> from', ''.join(
    f'        self->{m} = from->{m};\n' for m in 'mass position velocity acceleration gravity moment rotation rotVelocity rotAcceleration scale'.split()))
f('Initialize__7CObjectFf', 'void', f'{S}, Float mass', '''
        // The original copies a CVector3 (0, 0, 0) whose w it never set: the word its stack held.
        Frame<0x10> frame;
        const Vec4 zero{0.0f, 0.0f, 0.0f, *Pointer<float>(frame + 0xc)};
        self->mass = float(mass);
        self->moment.x = self->moment.y = self->moment.z = 1.0f;
        self->scale.x = self->scale.y = self->scale.z = 1.0f;
        self->position.x = self->position.y = self->position.z = 0.0f;
        self->gravity = self->acceleration = self->velocity = zero;
        self->rotAcceleration = self->rotVelocity = self->rotation = zero;''')


def setter(what, ty, src, touch, to):
    args = 'Float x, Float y, Float z' if ty == 'fff' else 'Pointer<float> xyz'
    f(f'Set{what}__6CFrameF{ty}', 'void', 'Pointer<CFrame> self, ' + args,
      ('        self->touched = 1;\n' if touch else '') +
      ('        self->noRotation = 0;\n        self->unknown23c = 0;\n' if what == 'Rotation' else '') +
      f'        if ({" && ".join(f"Float({g}) == {s}" for g, s in zip(to, src))})\n            return;\n' +
      ''.join(f'        {g} = float({s});\n' if ty == 'fff' else f'        {g} = {s};\n' for g, s in zip(to, src)) +
      '        self->matrixValid = 0;\n' + ('        self->rotType |= 1;\n' if what == 'Rotation' else ''))


for w in ('Position', 'Scale'):
    m = [f'self->{w.lower()}.{c}' for c in 'xyz']
    setter(w, 'fff', list('xyz'), w == 'Position', m)
    setter(w, 'Pf', ['xyz[0]', 'xyz[1]', 'xyz[2]'], w == 'Position', m)
setter('Rotation', 'fff', list('xyz'), True, [f'self->rotation[{i}]' for i in range(3)])
f('GetRotation__6CFrameFPf', 'void', 'Pointer<CFrame> self, Pointer<float> out', '''
        if (self->noRotation)
        {
            for (int i = 0; i < 4; ++i)
                out[i] = 0.0f;
        }
        else
        {
            sceVu0CopyVector(out, AddressOf(self, rotX));
        }''')
f('GetInverseMatrix__6CFrameFv', 'int', 'Pointer<CFrame> self', '''
        Local<FMatrix> world;
        CFrame_GetLWMatrix(self, &world);
        const Pointer<FMatrix> inverse(self.address + 0x190);
        sceVu0InversMatrix(inverse, &world);
        return int(inverse.address);''')
f('GetWorldPosition__6CFrameFPfPf', 'void', 'Pointer<CFrame> self, Pointer<Vec4> out, Pointer<Vec4> local', '''
        Local<FMatrix> world;
        local->w = 1.0f;
        CFrame_GetLWMatrix(self, &world);
        sceVu0ApplyMatrix(out, &world, local);''')
f('SetTransMatrix__6CFrameFPf', 'void', 'Pointer<CFrame> self, Address quaternion', '''
        self->matrixValid = 0;
        const Pointer<FMatrix> local(self.address + 0x1d0);
        const Pointer<FVector> translation = AddressOf(local, m30).as<FVector>();
        const FVector kept = *translation;
        QuatToMat(quaternion, local);
        *translation = kept;''')
f('SetPos__7CCameraFP6CFramefff', 'void', 'Pointer<CCamera> self, Address, Float x, Float y, Float z', '''
        const FVector position{x, y, z, 1.0f};
        *AddressOf(self, positionX).as<FVector>() = position;
        *AddressOf(self, nextPosX).as<FVector>() = position;''')
f('SetPos__7CCameraFPf', 'void', 'Pointer<CCamera> self, Pointer<float> xyz', '''
        CCamera_SetPos2(self, nullptr, xyz[0], xyz[1], xyz[2]);''')
f('GetDir__7CCameraFPf', 'void', 'Pointer<CCamera> self, Pointer<float> dir',
  ''.join(f'        dir[{i}] = float(Float(self->ref.{c}) - self->position.{c});\n' for i, c in enumerate('xyz')))
f('GetRef__7CCameraFPf', 'void', 'Pointer<CCamera> self, Pointer<float> out', '''
        sceVu0CopyVector(out, AddressOf(self, refX));''')
for n, at in (('NORMAL', (0x58,)), ('FOLLOW', (0xd0, 0xd4, 0xd8)), ('K', (0xe0, 0xe4, 0xe8)), ('WINDEFFECT', (0x54,)), ('GRAVITY', (0xc0, 0xc4, 0xc8))):
    f(f'Command{n}__FPPv', 'void', 'Pointer<Pointer<float>> args',
      ''.join(f'        *Pointer<float>(get(world().clothCloth.address) + {a:#x}) = *args[{i}];\n' for i, a in enumerate(at)))
f('push__10CRunScriptF12RS_STACKDATA', 'void', 'Pointer<CRunScript> self, uint64_t data', '''
        CRunScript_check_stack(self);
        const Pointer<uint64_t> slot(self->top.address);
        self->top = self->top + 1;
        *slot = data;''')
f('pop__10CRunScriptFv', 'void', 'Pointer<RS_STACKDATA> result, Pointer<CRunScript> self', '''
        self->top = self->top - 1;
        *result = *self->top;''')

# the records every source has, by their own names
import re
AXES = {'CCamera': {'nextPosition': 'nextPos', 'position': 'position', 'nextRef': 'nextRef', 'ref': 'ref'}, 'CFrame': {'position': 'pos', 'scale': 'scale'}}


def records(b):
    for c, ms in AXES.items():
        if f'Pointer<{c}> self' in b:
            for m, n in ms.items():
                b = re.sub(rf'self->{m}\.([xyz])\b', lambda q: 'self->' + n + q[1].upper(), b)
    b = re.sub(r'self->rotation\[(\d)\]', lambda q: 'self->rot' + 'XYZ'[int(q[1])], b) if 'Pointer<CFrame> self' in b else b
    b = re.sub(r'\bFloat\((self->\w+(?:\.\w)?)\)', r'\1', b)
    b = re.sub(r'= float\((\w+)\);', r'= \1;', b)
    b = re.sub(r'= float\((self->\w+ - self->\w+)\);', r'= \1;', b)
    b = b.replace('Pointer<float>', 'Pointer<Float>').replace('unknown23c', 'word23C')
    b = b.replace('Pointer<Vec4>', 'Pointer<FVector>').replace('const Vec4 zero', 'const FVector zero')
    b = re.sub(r'\bPointer<(CCamera|CFrame|CObject|CRunScript)>', r'Pointer<decomp::\1>', b).replace('RS_STACKDATA>', 'ScriptStackData>')
    return b.replace('self->top', 'self->stackTop')


o = [records(b) for b in o]
open('build/pending/hand/simple.cpp', 'w', newline='\n').write('\n'.join(o))
