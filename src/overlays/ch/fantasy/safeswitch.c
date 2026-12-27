#include "common.h"

extern ActorData D_80800288_chfantasysafeswitch;


void func_80103110(Actor*, u32);


typedef struct {
    u8 pad0[0x65];
    u8 unk65;
    u8 pad66[0xC];
    u16 unk72;
} Struct_fantasy_safeswitch_arg0;

void chfantasysafeswitch_init(Struct_fantasy_safeswitch_arg0 *arg0) {
    arg0->unk65 = (u8) (arg0->unk65 & 0xFFEF);
    func_80103110(arg0, 0);
}


void chfantasysafeswitch_update(Struct_fantasy_safeswitch_arg0 *arg0) {
    if ((((u32) arg0->unk72 >> 0xA) == 2) && (actor_isAnimStopped() != 0)) {
        func_80102424(arg0, 3);
    }
}

Actor* _subaddiefind_findActorByPropId(s32 propId, s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
s32 collision_findLineHit(f32[3], f32[3], f32[3], s32);
s32 map_getCurrent(void);
s32 event_sendToActorsOfType(s32 propId, s32 eventId, s32);
void _glcutDll_startCutscene(s32, u32);
s32 flag_getValue(s32 index);
s32 actor_preDraw(Actor*);
void modelRender_setAppendageVisibility(s32, s32);

s32 chfantasysafeswitch_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    Actor *temp_v0;
    f32 sp30[3];
    f32 sp24[3];

    switch (arg1) {
        case 0x40:
            if (arg0->unk70_10 == 1) {
                temp_v0 = _subaddiefind_findActorByPropId(0x2B2, 0);
                if (temp_v0 != NULL) {
                    ml_vec3f_copy(sp30, temp_v0->position);
                    ml_vec3f_assign_value(sp24, arg0->position[0], arg0->position[1] + 40.0f, arg0->position[2]);
                    if (collision_findLineHit(sp30, sp24, &arg0->actorDataf[4], 0)) {
                        return 0;
                    }
                }
                func_80102424(arg0, 2);
                func_80103110(arg0, 1);
                arg0->unk64_20 = TRUE;
            }
            return 1;
        case 0x39:
            if (arg0->unk64_20) {
                if (map_getCurrent() == 0x13A) {
                    event_sendToActorsOfType(0x417, 0x49, arg0->unk74_7 + 0x1F);
                } else {
                    _glcutDll_startCutscene(0x13A, arg0->unk74_7 + 0x1F);
                }
                arg0->unk64_20 = FALSE;
                func_80102424(arg0, 3);
                return 1;
            }
            return 0;
        case 0x95:
            if (flag_getValue(arg0->unk74_7 + 0x357)) {
                func_80102424(arg0, 3);
            } else {
                func_80102424(arg0, 1);
            }
            return 1;
        case 0x1F:
            actor_preDraw(arg0);
            modelRender_setAppendageVisibility(1, arg0->unk74_7 - 0x31);
            return 1;
    }
    return 0;
}

ActorData* chfantasysafeswitch_getActorData()
{
    return &D_80800288_chfantasysafeswitch;
}
