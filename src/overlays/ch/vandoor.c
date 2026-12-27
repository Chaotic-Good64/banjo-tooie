#include "common.h"

typedef struct {
    u8 pad0[0x18];
    f32 unk18[3];
    u8 pad24[4];
    f32 unk28[3];
    u8 pad34[4];
    f32 scale;
    u8 pad3C[0x14];
    s32 unk50;
    u8 pad54[0x22];
    u16 unk76_7 : 9;
    u16 pad76_0 : 7;
} Struct_chvandoor_init;

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
    u8 pad54[0x4];
    f32 unk58;
} Struct_ch_vandoor_arg0;

extern Actor *B_80800690_chvandoor[];

Actor *_subaddiefind_findActorByPropId(s32, s32 *);
Actor *_subaddiefind_findNextActorByPropId(s32, s32 *);
s32 player_findCharacterNotInMask(s32);
void actor_setDrawListBit(Actor *, s32);
s32 timer_reachedZero(f32*);
void ml_vec3f_interpolate(f32*, f32*, f32*, f32);
s32 event_sendToActorsOfType(s32 propId, ActorEventId eventId, s32);
s32 _subaddieaudioloop_update(Actor*, f32*, u32, u32*);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 ml_vec3f_distance_sq(f32 a[3], f32 b[3]);
void character_getCoords(s32, f32[3]);

void chvandoor_setState(Struct_ch_vandoor_arg0 *arg0, s32 arg1);
s32 chvandoor_isNearestDoorDistant(Actor *actor);

void chvandoor_update(Actor *arg0);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chvandoor_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chvandoor_eventHandler(Actor *this, s32 arg1, s32 arg2);

ActorData D_80800640_chvandoor = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x3CC,
    /*0x4*/ 0x7A5,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chvandoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chvandoor_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chvandoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80800688_chvandoor[2] = { 0x00130507, 0x00000000 };

ActorData* chvandoor_getActorData()
{
    return &D_80800640_chvandoor;
}

void chvandoor_init(Actor *this) {
    s32 flag = ((Struct_chvandoor_init *)this)->unk76_7 + 0xA08;

    ml_vec3f_copy(((Struct_chvandoor_init *)this)->unk18, this->position);
    ml_vec3f_copy(((Struct_chvandoor_init *)this)->unk28, this->position);
    ((Struct_chvandoor_init *)this)->unk28[1] += ((Struct_chvandoor_init *)this)->scale * 300.0f;
    ((Struct_chvandoor_init *)this)->unk50 = flag;
    if (!character_includedInTransformMask(character_getActiveIndex(), 0x8000)) {
        flag_setValueFalse(flag);
    }
    if (flag_getValue(flag)) {
        chvandoor_setState(this, 3);
        ml_vec3f_copy(this->position, ((Struct_chvandoor_init *)this)->unk28);
    } else {
        chvandoor_setState(this, 1);
    }
    actor_setDrawListBit(this, 0);
    if (map_getCurrent() == 0xE7) {
        _subaddieDll_updateMarkerTransform(this);
    }
}

void chvandoor_update(Actor *arg0) {
    s32 moving = FALSE;
    s32 done;
    f32 temp;
    s32 done2;

    switch (arg0->unk70_10) {
        case 1:
            break;
        case 2:
            done = timer_reachedZero(&arg0->unk58);
            ml_vec3f_interpolate(arg0->position, &arg0->actorDataf[0], &arg0->actorDataf[4], ml_map_f(arg0->unk58, 0.0f, 2.0f, 1.0f, 0.0f));
            if (done) {
                chvandoor_setState(arg0, 3);
            }
            moving = !done;
            break;
        case 3:
            if (chvandoor_isNearestDoorDistant(arg0)) {
                event_sendToActorsOfType(0x3CC, 8, arg0->unk74_7);
            }
            break;
        case 4:
            done2 = timer_reachedZero(&arg0->unk58);
            ml_vec3f_interpolate(arg0->position, &arg0->actorDataf[0], &arg0->actorDataf[4], ml_map_f(arg0->unk58, 0.0f, 2.0f, 0.0f, 1.0f));
            if (done2) {
                chvandoor_setState(arg0, 1);
            }
            moving = !done2;
            break;
    }
    _subaddieaudioloop_update(arg0, arg0->position, moving, D_80800688_chvandoor);
}

s32 chvandoor_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    f32 sp1C[3];

    switch (arg1) {
        case 0x19:
            if (this->unk70_10 == 1) {
                character_getCoords(arg2, sp1C);
                if (ml_vec3f_distance_sq(sp1C, this->position) < 250000.0f) {
                    event_sendToActorsOfType(0x3CC, 7, this->unk74_7);
                }
            }
            break;
        case 7:
            if (arg2 != this->unk74_7) {
                return 0;
            }
            chvandoor_setState(this, 2);
            return 1;
        case 8:
            if (arg2 != this->unk74_7) {
                return 0;
            }
            chvandoor_setState(this, 4);
            return 1;
        default:
            return 0;
    }
    return 1;
}

void chvandoor_setState(Struct_ch_vandoor_arg0 *arg0, s32 arg1) {
    func_80101FDC();
    switch (arg1) {                                 /* irregular */
    case 1:
        func_80103110(arg0, 0);
        flag_setValueFalse(arg0->unk50);
        return;
    case 2:
        func_80103110(arg0, 1);
        arg0->unk58 = 2.0f;
        flag_setValueTrue(arg0->unk50);
        return;
    case 3:
        func_80103110(arg0, 1);
        return;
    case 4:
        arg0->unk58 = 2.0f;
        return;
    }
}

s32 chvandoor_isNearestDoorDistant(Actor *actor) {
    f32 position[3];
    s32 iterator[2];
    Actor *door;
    s32 character;
    s32 count;
    s32 i;
    s32 j;

    character = player_findCharacterNotInMask(0x10000);
    count = 0;
    if (character == -1) {
        return FALSE;
    }
    character_getCoords(character, position);
    for (door = _subaddiefind_findActorByPropId(0x3CC, iterator); door != NULL; door = _subaddiefind_findNextActorByPropId(0x3CC, iterator)) {
        if (actor->unk74_7 == door->unk74_7) {
            B_80800690_chvandoor[count++] = door;
        }
    }
    for (i = 1; i < count; i++) {
        for (j = i; j > 0 && ml_vec3f_distance_sq(B_80800690_chvandoor[j]->position, position) < ml_vec3f_distance_sq(B_80800690_chvandoor[j - 1]->position, position); j--) {
            door = B_80800690_chvandoor[j];
            B_80800690_chvandoor[j] = B_80800690_chvandoor[j - 1];
            B_80800690_chvandoor[j - 1] = door;
        }
    }
    if (actor != B_80800690_chvandoor[0]) {
        return FALSE;
    }
    return ml_vec3f_distance_sq(B_80800690_chvandoor[0]->position, position) > 2250000.0f;
}
