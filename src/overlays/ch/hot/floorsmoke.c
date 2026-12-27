#include "common.h"
#include "gameflags.h"

extern ActorData D_808002D0_chhotfloorsmoke;
ActorData* chhotfloorsmoke_getActorData()
{
    return &D_808002D0_chhotfloorsmoke;
}

typedef struct {
    u8 pad0[0x65];
    u8 unk65;
    u8 pad66[0x8];
    u16 unk6E;
} Struct_hot_floorsmoke_arg0;

void chhotfloorsmoke_init(Struct_hot_floorsmoke_arg0 *arg0) {
    s32 temp_v0;

    ((Actor *)(arg0))->unk64_20 = 1;
    temp_v0 = map_getCurrent();
    if (temp_v0 != 0xD1) {
        if (temp_v0 != 0x12B) {
            arg0->unk6E = (u16) (arg0->unk6E & 0xFE00);
            return;
        }
        arg0->unk65 = (u8) (arg0->unk65 & 0xFFEF);
        arg0->unk6E = (u16) ((arg0->unk6E & 0xFE00) | 2);
        return;
    }
    arg0->unk6E = (u16) ((arg0->unk6E & 0xFE00) | 1);
}

void func_80101FDC(Actor *, u32);
void chhotfloorsmoke_spawn(Actor *);
void chhotfloorsmoke_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            chhotfloorsmoke_spawn(actor);
            break;
        case 2:
            if (timer_reachedZero(&actor->unk58)) {
                func_80101FDC(actor, 1);
            }
            break;
    }
}

void gcbound_getRandomPoint(s32, f32 *);
void func_80101FDC(Actor *, u32);
f32 rand_fBounded(f32, f32);
void chhotfloorsmoke_emit(Actor *, f32 *);

void chhotfloorsmoke_spawn(Actor *arg0) {
    f32 sp34;
    f32 sp28[3];

    switch (arg0->unk6C_0) {
        case 1:
            if (!flag_getValue(FLAG2_66F_UNK)) {
                return;
            }
            sp34 = rand_fBounded(1.0f, 1.5f);
            break;
        case 2:
            sp34 = rand_fBounded(1.0f, 1.5f);
            break;
        default:
            sp34 = rand_fBounded(2.0f, 3.0f);
            break;
    }
    gcbound_getRandomPoint(arg0->unk70_25 - 1, sp28);
    sp28[1] = arg0->position[1];
    chhotfloorsmoke_emit(arg0, sp28);
    func_80101FDC(arg0, 2);
    arg0->unk58 = sp34;
}

s32 coords_isSphereVisible(f32 *, f32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void _subaddieaudioquick_playSound(Actor *, f32[3], s32 *);
extern s32 D_80800318_chhotfloorsmoke[];
extern s32 D_80800350_chhotfloorsmoke[];
extern s32 D_80800388_chhotfloorsmoke[];

void chhotfloorsmoke_emit(Actor *arg0, f32 *arg1) {
    f32 sp34[3];
    f32 sp28[3];

    if (coords_isSphereVisible(arg1, 500.0f)) {
        ml_vec3f_copy(sp34, arg1);
        sp34[1] -= 400.0f;
        ml_vec3f_copy(sp28, arg1);
        sp28[1] -= 20.0f;
        func_800BABB8(0, sp28, sp34, 1.0f, (arg0->unk6C_0 == 2) ? D_80800350_chhotfloorsmoke : D_80800318_chhotfloorsmoke);
    }
    if (arg0->unk64_20 && !flag_getValue(FLAG2_66F_UNK)) {
        _subaddieaudioquick_playSound(arg0, arg1, D_80800388_chhotfloorsmoke);
    }
}
