#include "ch/temple/internaldoor.h"

extern ActorData D_808001C0_chtempleinternaldoor;
ActorData* chtempleinternaldoor_getActorData()
{
    return &D_808001C0_chtempleinternaldoor;
}
typedef struct {
    f32 unk0;
    s32 unk4;
} Struct_chtempleinternaldoor_20C;

extern u8 D_8012762C;
extern Struct_chtempleinternaldoor_20C D_8080020C_chtempleinternaldoor[];

s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void func_80101FDC(Actor *, u32);

void chtempleinternaldoor_init(Actor *actor) {
    s32 type;
    s32 flags;
    f32 dist;

    type = actor->unk74_7 - 0x32;
    switch (type) {
    case 0:
        flags = 0;
        break;
    case 1:
    case 10:
    case 11:
        if (D_8012762C == 0x1B) {
            flags = 0;
        } else {
            func_80101FDC(actor, 4);
            flags = 0;
        }
        break;
    default:
        flags = 0x1060A;
        break;
    }
    dist = D_8080020C_chtempleinternaldoor[type].unk0;
    if (_chdoormake_openToOffset(actor, 0.0f, 90.0f, dist, flags, -1)) {
        _chdoormake_setMotionSpeed(actor, 2.0f);
        _chdoormake_entrypoint_7(actor, 0x40A00000);
        _chdoormake_setPreset(actor, 5);
    }
}


typedef struct {
    u8 pad0[0x72];
    u16 unk72;
} Struct_temple_internaldoor_arg0;

void chtempleinternaldoor_update(Struct_temple_internaldoor_arg0 *arg0) {
    _chdoor_update();
    if (((u32) arg0->unk72 >> 0xA) == 1) {
        _chdoormake_entrypoint_7(arg0, 0x40A00000);
    }
}


void chtempleinternaldoor_setModel(Actor *);

void chtempleinternaldoor_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        chtempleinternaldoor_setModel((Actor *)arg0);
    }
    _chdoor_eventHandler(arg0, arg1, arg2);
}

extern u16 D_80800208_chtempleinternaldoor[][4];

void chtempleinternaldoor_setModel(Actor *actor) {
    s32 index = *(u16 *)((u8 *)actor + 0x76);

    index = ((u32)index >> 7) - 0x32;
    func_80103140(actor, D_80800208_chtempleinternaldoor[index][0], actor->marker->unk16);
}
