#include "common.h"
#include "gameflags.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    s32 unk4;
    u16 unk8;
    s16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
} Struct_chdinoswitches_80800B20;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Struct_dino_switches_arg0;

extern s32 D_8011A270[];
extern s32 D_8011A248[];

void _chdinoswitches_updateEvent();
void *meter_getEmptyCallback(s32);
void meter_setEmptyCallback(s32, void *, s32);
s32 _chswitch_initWithAnimation(Actor *, enum flag_e);
void _chswitch_setFlags(Actor*, s32);
void _chswitch_entrypoint_9(Actor *);
s32 event_sendToActorByMarker(ActorMarker *, s32, s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
s32 character_includedInTransformMask(s32, s32);
s32 meter_isActive(s32);
s32 actor_disableCollision(Actor *);
void actor_setFlags(Actor*, s32);
u32 _gcaudiolist_play(u32);
s32 map_getCurrent(void);
void event_setPointerArg(void *);
s32 _chswitch_actor33F_eventHandler(Actor *, s32, s32);
s32 _subaddiefind_linkActorByVariant(Actor *, s32, s32);
s32 _glcutDll_startCutscene(s32, s32);                     /* extern */
s32 _subaddiefind_findActorByVariant(s32, s32);              /* extern */
s32 event_sendToActor(s32, s32, s32);                     /* extern */
s32 event_sendToActorsOfType(s32, s32, s32);                /* extern */
s32 flag_getValue(s32);                               /* extern */
s32 flag_setValueFalse(s32);                            /* extern */
s32 func_80103110(s32, s32);                            /* extern */
s32 actor_isAnimAt(Actor*, f32);
void flag_setValueTrue(GameFlag);
void actor_setAnimTimer(Actor*, f32);
void func_80102424(Actor*, s32);
s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);
void _chdoormake_setEntryValue(Actor *, s32, s32);
void _chdoormake_entrypoint_12(Actor *, s32, s32);
void actor_setDrawListBit(Actor *, s32);
s32 collectable_isCollected(s32, s32);
s32 func_80103140(Actor*, u32, u16);

s32 chdinoswitches_findIndex(Actor *arg0);
void chdinoswitches_setModel(Actor *this);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chdinoswitches_Anim;

void _chswitch_update(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chdinoswitches_setSwitchState(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chdinoswitches_actor130_eventHandler(Actor *this, s32 event, s32 arg2);
s32 chdinoswitches_actor433_eventHandler(Actor *actor, s32 event, s32 arg2);
void chdinoswitches_update(Actor *actor);
void *func_80108ED0();
void chdinoswitches_init(Actor *actor);
void _bsbtrot_ttrotWalk_init(Actor *);
s32 chdinoswitches_eventHandler(Actor *actor, s32 event, s32 arg2);
void _chdoor_update(Actor *);
void chdinoswitches_actor364_init(Actor *arg0);
s32 chdinoswitches_actor364_eventHandler(Struct_dino_switches_arg0 *arg0, s32 arg1, s32 arg2);

Struct_chdinoswitches_80800B20 D_80800B20_chdinoswitches[12] = {
    { 50, 198, 0x400, 0x7B9, 5, 0x7C4, 0x821, 282, 198 },
    { 51, 199, 512, 0x7B8, 7, 0x7C4, 0x821, 282, 199 },
    { 52, 200, 1, 0x942, 9, 0x7C4, 0x821, 282, 200 },
    { 52, 384, 0, 0x948, 4, 0x7C4, 0x821, 274, 384 },
    { 53, 0xA10, 0x40000, 0x784, 32, 0x7C4, 0x1882, 274, 0x676 },
    { 55, 810, 0, 0x7CE, 63, 0x7C4, 0x821, 274, 810 },
    { 50, 362, -1, 0x7CD, -1, 0x7C4, 0x821, 277, 362 },
    { 50, 388, -1, 0x7CD, -1, 0x7C4, 0x821, 281, 388 },
    { 51, 389, -1, 0x7CD, -1, 0x7C4, 0x821, 281, 389 },
    { 50, 387, -1, 0x7CD, 23, 0x7C4, 0x821, 278, 387 },
    { 50, 386, -1, 0x7CD, -1, 0x7C4, 0x821, 187, 386 },
    { 50, 227, -1, 0x7CD, 8, 0x7C4, 0x821, 197, 227 },
};

Struct_chdinoswitches_Anim D_80800C10_chdinoswitches[4] = {
    { 0.0f, 0, 0 },
    { 0.0f, 0, 0 },
    { 1.25f, 0x8E, 2 },
    { 1.25f, 0x8E, 4 },
};

ActorData D_80800C30_chdinoswitches = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x130,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdinoswitches_setSwitchState,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x800C,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chdinoswitches_actor130_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800C78_chdinoswitches = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x433,
    /*0x4*/ 0x784,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdinoswitches_setSwitchState,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x800C,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chdinoswitches_actor433_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800CC0_chdinoswitches = {
    /*0x0*/ 0x9C,
    /*0x2*/ 0x434,
    /*0x4*/ 0x749,
    /*0x6*/ 1,
    /*0x8*/ D_80800C10_chdinoswitches,
    /*0xC*/ chdinoswitches_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdinoswitches_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chdinoswitches_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800D08_chdinoswitches = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x364,
    /*0x4*/ 0x7C4,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4002,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdinoswitches_actor364_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chdinoswitches_actor364_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chdinoswitches_actor130_getActorData()
{
    return &D_80800C30_chdinoswitches;
}

ActorData* chdinoswitches_actor433_getActorData()
{
    return &D_80800C78_chdinoswitches;
}

ActorData* chdinoswitches_actor434_getActorData()
{
    return &D_80800CC0_chdinoswitches;
}

ActorData* chdinoswitches_actor364_getActorData()
{
    return &D_80800D08_chdinoswitches;
}

void chdinoswitches_setSwitchState(Actor *actor) {
    s32 index;

    index = chdinoswitches_findIndex(actor);
    actor->actorData[0] = index;
    if (index == 4 && (flag_getValue(FLAG2_676_UNK) || collectable_isCollected(0x18, 0))) {
        flag_setValueTrue(FLAG3_A10_UNK);
    }
    _chswitch_initWithAnimation(actor, D_80800B20_chdinoswitches[index].unk2);
    _chswitch_setFlags(actor, D_80800B20_chdinoswitches[index].unk4);
    if (actor->actorData[0] == 4) {
        if (flag_getValue(D_80800B20_chdinoswitches[index].unk2)) {
            func_80103110(actor, 0);
        }
    } else {
        _chswitch_entrypoint_9(actor);
    }
}

s32 chdinoswitches_findIndex(Actor *arg0) {
    s32 map = map_getCurrent();
    s32 i;

    for (i = 1; i < 12; i++) {
        if (map == D_80800B20_chdinoswitches[i].unk10 && arg0->unk74_7 == D_80800B20_chdinoswitches[i].unk0) {
            return i;
        }
    }
    return 0;
}

void chdinoswitches_setModel(Actor *this) {
    s32 idx = this->actorData[0];

    actor_setModelKeepAnimCtrl(this, D_80800B20_chdinoswitches[idx].unk8, this->marker->unk16);
}

s32 chdinoswitches_actor130_eventHandler(Actor *this, s32 event, s32 arg2) {
    s32 pad[2];
    ActorMarker *marker;
    s32 idx;

    switch (event) {
        case 7:
            marker = this->unk3C;
            if (marker != NULL) {
                event_sendToActorByMarker(marker, event, 0);
            }
            break;
        case 0x95:
            _subaddiefind_linkActorByVariant(this, 0x364, this->unk74_7);
            chdinoswitches_setModel(this);
            return _chswitch_actor33F_eventHandler(this, event, arg2);
        case 0x99:
            if (this->unk74_21) {
                idx = this->actorData[0];
            } else {
                idx = chdinoswitches_findIndex(this);
            }
            switch (D_80800B20_chdinoswitches[idx].unk8) {
                case 0x7B8:
                case 0x7B9:
                case 0x942:
                    event_setPointerArg(D_8011A270);
                    break;
                default:
                    event_setPointerArg(D_8011A248);
                    break;
            }
            break;
        default:
            return _chswitch_actor33F_eventHandler(this, event, arg2);
    }
    return 1;
}

s32 chdinoswitches_actor433_eventHandler(Actor *actor, s32 event, s32 arg2) {
    s32 type;
    s32 id;

    switch (event) {
        case 7:
            if (!collectable_isCollected(0x18, 0)) {
                func_80103110(actor, 0);
                event_sendToActorByMarker(actor->unk3C, 7, 0);
                func_800CE8D8(0, 35.0f, 0x23);
                func_800CE88C(0, 1);
                meter_setEmptyCallback(0, _chdinoswitches_updateEvent, 0);
            }
            break;
        case 0x91:
            if (character_includedInTransformMask(arg2, 0x40000) && meter_isActive(0) && meter_getEmptyCallback(0) == _chdinoswitches_updateEvent) {
                func_800CE8D8(0, 35.0f, 0x23);
                meter_setEmptyCallback(0, _chdinoswitches_updateEvent, 0);
            }
            return _chswitch_actor33F_eventHandler(actor, event, arg2);
        case 8:
            func_80103110(actor, 1);
            break;
        case 0x99:
            event_setPointerArg(D_8011A248);
            break;
        case 0xB7:
            type = arg2 & 0xFFFF;
            id = (arg2 >> 16) & 0xFFFF;
            if (type == 0 && id == 0x18) {
                if (meter_isActive(0) && meter_getEmptyCallback(0) == _chdinoswitches_updateEvent) {
                    meter_setEmptyCallback(0, NULL, 0);
                    func_800CE88C(0, 0);
                }
                if (actor->unk3C != NULL) {
                    event_sendToActorByMarker(actor->unk3C, 7, 0);
                }
            }
            break;
        case 0x95:
            _subaddiefind_linkActorByVariant(actor, 0x364, actor->unk74_7);
            _chswitch_actor33F_eventHandler(actor, event, arg2);
            if (flag_getValue(D_80800B20_chdinoswitches[actor->actorData[0]].unk2)) {
                func_80103110(actor, 0);
            }
            break;
        default:
            return _chswitch_actor33F_eventHandler(actor, event, arg2);
    }
    return 1;
}

void chdinoswitches_updateEvent(s32 arg0, s32 arg1) {
    s32 sp1C;
    s32 sp18;

    if (map_getCurrent() == 0x112) {
        sp1C = _subaddiefind_findActorByVariant(0x364, 0x35);
        sp18 = _subaddiefind_findActorByVariant(0x433, 0x35);
        event_sendToActorsOfType(0x433, 8, 0);
        event_sendToActor(sp1C, 8, 0);
        func_80103110(sp18, 1);
        return;
    }
    if (flag_getValue(FLAG3_A3A_UNK) == 0) {
        _glcutDll_startCutscene(0x112, 0x37);
        return;
    }
    flag_setValueFalse(FLAG3_A10_UNK);
    flag_setValueFalse(FLAG2_676_UNK);
}

void chdinoswitches_init(Actor *actor) {
    s32 index = chdinoswitches_findIndex(actor);

    actor->actorData[0] = index;
    if (flag_getValue(D_80800B20_chdinoswitches[index].unk2)) {
        func_80102424(actor, 3);
        actor_setAnimTimer(actor, 0.3f);
        actor_disableCollision(actor);
    }
    if (actor->actorData[0] == 3) {
        actor_setFlags(actor, 0x44);
    }
}

void chdinoswitches_update(Actor *actor) {
    if ((actor->unk70_10 == 2) && actor_isAnimAt(actor, 0.3f)) {
        flag_setValueTrue(D_80800B20_chdinoswitches[actor->actorData[0]].unk2);
        func_80102424(actor, 3);
        actor_setAnimTimer(actor, 0.3f);
        func_80103110((s32)actor, 0);
        if (actor->unk3C != NULL) {
            event_sendToActorByMarker(actor->unk3C, 7, 0);
        }
    }
}

s32 chdinoswitches_eventHandler(Actor *actor, s32 event, s32 arg2) {
    switch (event) {
        case 0x40:
            _gcaudiolist_play(0);
            func_80102424(actor, 2);
            actor_disableCollision(actor);
            func_80103110(actor, 1);
            break;
        case 0x95:
            _subaddiefind_linkActorByVariant(actor, 0x364, actor->unk74_7);
            chdinoswitches_setModel(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

void chdinoswitches_actor364_init(Actor *arg0) {
    Struct_chdinoswitches_80800B20 *entry;
    s32 index;

    index = chdinoswitches_findIndex(arg0);
    arg0->actorData[0] = index;
    entry = &D_80800B20_chdinoswitches[index];
    if (index == 4 && collectable_isCollected(0x18, 0)) {
        flag_setValueTrue(entry->unk12);
    }
    if (_chdoormake_openToOffset(arg0, 0.0f, 90.0f, arg0->scale * 350.0f, entry->unkE, entry->unk12)) {
        _chdoormake_setMotionSpeed(arg0, 2.75f);
        _chdoormake_setPreset(arg0, 0xE);
        if (entry->unkA != -1) {
            _chdoormake_entrypoint_9(arg0, 0, entry->unkA, 0x10);
        }
    }
    switch (arg0->actorData[0]) {
        case 3:
            actor_setDrawListBit(arg0, 0);
            break;
        case 4:
            _chdoormake_entrypoint_9(arg0, 1, 0x23, 0x810);
            _chdoormake_entrypoint_12(arg0, 1, 0x37);
            _chdoormake_setEntryValue(arg0, 1, 0xA3A);
            _chdoormake_setEntryValue(arg0, 0, 0xA23);
            break;
    }
}

void func_80800A48_chdinoswitches(this)
    Actor *this;
{
    s32 idx = this->actorData[0];

    func_80103140(this, D_80800B20_chdinoswitches[idx].unkC, this->marker->unk16);
}

s32 chdinoswitches_actor364_eventHandler(Struct_dino_switches_arg0 *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {                                 /* irregular */
    case 0xB:
        if ((arg0->unk18 == 4) && (arg2 == 0x23) && (_glcutDll_isCutsceneActive(0x37) != 0)) {
            _glcutDll_finishMapTransition();
        }
        return 3;
    case 0x95:
        func_80800A48_chdinoswitches();
        /* fallthrough */
    default:
        return _chdoor_eventHandler(arg0, arg1, arg2);
    }
}
