#include "common.h"

void activePlayer_setControlsLocked(s32);
void _subaddielink_init(s32*);

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    u8 padC[4];
    f32 unk10;
} Struct_subaddieitem_C0;

void subaddieitem_init(Struct_subaddieitem_C0 *item, s32 arg1, s32 arg2, s32 arg3) {
    item->unk0 = 0;
    item->unk4 = arg1;
    item->unk6 = arg2;
    item->unk1 = arg3;
    item->unk2 = 0;
    item->unk3 = 0;
    item->unk10 = 0.0f;
    _subaddielink_init(&item->unk8);
}

void subaddieitem_setType(u8 *arg0, s32 arg1) {
    *(u8 *)(arg0 + 0x2) = arg1;
}

void subaddieitem_lockControls(Struct_subaddieitem_C0 *item) {
    activePlayer_setControlsLocked(1);
    item->unk3 = 1;
    item->unk0 = 1;
    item->unk10 = 0.0f;
    _subaddielink_init(&item->unk8);
}

f32 time_getDelta(void);
s32 func_800902E4(f32*, f32, s32, Actor**);
s32 activePlayer_getHeldProp();
s32 activePlayer_tryThrowHeldProp();
void actor_getCenterPosition(Actor*, f32*);
void _subaddielink_setMarker(s32*, s32);
ActorMarker* activePlayer_getHeldMarker();
void func_80090768(void*);
s32 _subaddielink_getActor(s32*);
s32 _subaddielink_isValid(s32 *);
void subaddieitem_finishInteraction();

s32 subaddieitem_updateInteraction(Actor *arg0, f32 *arg1, Struct_subaddieitem_C0 *arg2) {
    s32 sp3C;
    f32 sp30[3];
    Actor *temp_v0;

    sp3C = 0;
    arg2->unk10 += time_getDelta();
    switch (arg2->unk0) {
        case 1:
            if (func_800902E4(arg0->position, arg2->unk6, arg2->unk4, &arg0) && (activePlayer_getHeldProp() == arg2->unk4) && activePlayer_tryThrowHeldProp()) {
                if (arg1 == NULL) {
                    arg1 = sp30;
                    actor_getCenterPosition(arg0, sp30);
                }
                _subaddielink_setMarker(&arg2->unk8, (s32) activePlayer_getHeldMarker());
                func_80090768(arg1);
                arg2->unk0 = 2;
            }
            break;
        case 2:
            if (!_subaddielink_isValid(&arg2->unk8)) {
                subaddieitem_finishInteraction(arg0, arg2, NULL);
            } else {
                temp_v0 = (Actor *) _subaddielink_getActor(&arg2->unk8);
                if (!temp_v0->unk64_22 && !temp_v0->unk64_23) {
                    subaddieitem_finishInteraction(arg0, arg2, temp_v0);
                }
            }
            break;
        case 3:
            if (arg2->unk3) {
                activePlayer_setControlsLocked(0);
                arg2->unk3 = 0;
            }
            _subaddielink_init(&arg2->unk8);
            arg2->unk0 = 0;
            sp3C = 1;
            break;
    }
    return sp3C;
}

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3;
    s16 unk4;
    u8 pad6[2];
    s32 unk8;
} Struct_subaddieitem_224;

void soundEffect_play(s32);

void subaddieitem_finishInteraction(Actor *arg0, Struct_subaddieitem_224 *arg1, Actor *arg2) {
    if (arg1->unk1 & 2) {
        soundEffect_play(0xE);
    }
    if ((arg1->unk1 & 1) && arg2 != NULL) {
        actor_mark_delete(arg2);
    }
    _subaddielink_init(&arg1->unk8);
    if (arg1->unk2) {
        inventory_addValue(inventory_getInventIdFromPropId(arg1->unk4), -arg1->unk2);
    }
    event_sendToActor(arg0, 0x2D, arg1->unk4);
    arg1->unk0 = 3;
}
