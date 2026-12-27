#include "common.h"
#include "gameflags.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_chtimetable_16C;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chtimetable_eh_arg2;

s32 _subaddiedialog_isPlayerPressingButtonInRange(f32 *, s32, s32, s32);
void actor_setScale(Actor *, f32);
s32 flag_getValue(s32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void player_getCachedCoords(f32 *);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
int ml_vec3f_within_bounds(f32*, f32*, f32*);
s32 _nodeprop_findByActorIdAndPosition_f32(s32, s32);
void _nodeprop_getPosition(s32, void *);
void flag_setValueTrue(s32);
void _glcutDll_init(void);
void _glcutDll_setTargetMap(s32);
void _glcutDll_setReturnMap(s32);
void _glcutDll_setCutsceneId(s32);
void _glcutDll_startUpdate(void);
void _gcdialogcamera_setScaledView(f32 *, f32);
s32 map_getCurrent(void);

void chtimetable_getPropPosition(s32 arg0, s32 arg1, u8 *arg2);
s32 chtimetable_findEntry(s32 arg0);
s32 chtimetable_isAvailable(s32 arg0, s32 arg1, s32 arg2);
void chtimetable_startCutscene(Actor *arg0, s32 arg1, s32 arg2);
s32 chtimetable_getTextId(s32 arg0);
s32 chtimetable_getNextMap(void);
s32 chtimetable_startDialogue(Actor *actor, s32 textId, s32 arg2);

void chtimetable_update(Actor *actor);
void func_80101870(Actor *, GraphicsBuffers *);
void chtimetable_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtimetable_eventHandler(Actor *actor, s32 event, s32 arg2);

Struct_chtimetable_16C D_80800730_chtimetable[7] = {
    { 215, 0x4ED, 0xCF5, 0x669, -1 },
    { 236, 0x4EE, 0xCF6, 0x66A, 150 },
    { 341, 0x4F3, 0xCFB, 0x6CC, 0x403 },
    { 276, 0x4F0, 0xCF8, 0x6AA, 356 },
    { 258, 0x4EF, 0xCF7, 0x6A9, 355 },
    { 297, 0x4F2, 0xCF9, 0x6BC, 464 },
    { 298, 0x4F1, 0xCFA, 0x6BB, 463 },
};

f32 D_808007BC_chtimetable[4] = { 260.0f, 175.0f, 175.0f, 75.0f };

ActorData D_808007CC_chtimetable = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x382,
    /*0x4*/ 0x931,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtimetable_update,
    /*0x10*/ NULL,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.5f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtimetable_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2452,
    /*0x40*/ chtimetable_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chtimetable_getPropPosition(s32 arg0, s32 arg1, u8 *arg2)
{
  f32 *new_var;
  u8 *new_var2;
  _nodeprop_getPosition(_nodeprop_findByActorIdAndPosition_f32(arg1 + 0x51F, arg0 + 4), arg2);
  *((f32 *) (((s8 *) arg2) + 8)) = -1100.0f;
  new_var2 = arg2;
  new_var = (f32 *) (((s8 *) new_var2) + 4);
  *new_var = -50.0f;
}

void chtimetable_init(Actor *actor) {
    actor_setScale(actor, actor->scale * 0.75f);
    chtimetable_getPropPosition((s32)actor, 0, (u8 *)&actor->actorDataf[4]);
    chtimetable_getPropPosition((s32)actor, 1, (u8 *)actor->actorDataf);
}

s32 chtimetable_findEntry(s32 arg0) {
    s32 i;

    for (i = 0; i < 11; i++) {
        if (arg0 == D_80800730_chtimetable[i].unk0) {
            return i;
        }
    }
    return -1;
}

s32 chtimetable_isAvailable(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;

    if (!flag_getValue(FLAG_086_PROGRESS_DEFEATED_OLD_KING_COAL)) {
        return 0;
    }
    if ((arg2 == 0x12A) && !flag_getValue(FLAG_171_PHYSICAL_HFP_ChuffysEngineCooled)) {
        return 0;
    }
    i = chtimetable_findEntry(arg2);
    if ((D_80800730_chtimetable[i].unk10 != -1) && !flag_getValue(D_80800730_chtimetable[i].unk10)) {
        return 0;
    }
    if (flag_getValue(D_80800730_chtimetable[i].unk4)) {
        return 0;
    }
    return 1;
}

void chtimetable_startCutscene(Actor *arg0, s32 arg1, s32 arg2) {
    s32 index = chtimetable_findEntry(arg2);

    flag_setValueTrue(D_80800730_chtimetable[index].unkC);
    flag_setValueTrue(FLAG2_6B7_UNK);
    _glcutDll_init();
    _glcutDll_setTargetMap(arg1);
    _glcutDll_setReturnMap(arg2);
    _glcutDll_setCutsceneId(0x72);
    _glcutDll_startUpdate();
}

s32 chtimetable_getTextId(s32 arg0) {
    return D_80800730_chtimetable[chtimetable_findEntry(arg0)].unk8;
}

s32 chtimetable_getNextMap(void) {
    Struct_chtimetable_16C *entry;
    Struct_chtimetable_16C *end;

    entry = D_80800730_chtimetable; end = &D_80800730_chtimetable[11];
    do {
        if (flag_getValue(entry->unk4) != 0) {
            return entry->unk0;
        }
        entry++;
    } while (entry != end);
    return -1;
}

s32 chtimetable_startDialogue(Actor *actor, s32 textId, s32 arg2) {
    s32 mapId;
    s32 current;

    arg2 |= 6;
    if (textId == 0) {
        if (flag_getValue(FLAG_095_PROGRESS_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED)) {
            mapId = chtimetable_getNextMap();
            current = map_getCurrent();
            if (mapId == current) {
                textId = 0xCF4;
            } else {
                textId = chtimetable_getTextId(mapId);
            }
        } else {
            textId = 0xCF3;
        }
    }
    _subaddiedialog_show(actor->marker, textId, arg2, actor->position, 0x42);
    actor->unk74_30 = TRUE;
    return 1;
}

void chtimetable_update(Actor *actor) {
    f32 playerPosition[3];
    f32 min[3];
    f32 max[3];

    if (!actor->unk74_30) {
        player_getCachedCoords(playerPosition);
        ml_vec3f_assign_value(min, -500.0f, 0.0f, -700.0f);
        ml_vec3f_assign_value(max, 0.0f, 1500.0f, 700.0f);
        ml_vec3f_add(min, &actor->actorDataf[4]);
        ml_vec3f_add(max, &actor->actorDataf[4]);
        if (ml_vec3f_within_bounds(min, max, playerPosition)) {
            if (!actor->unk64_20) {
                chtimetable_startDialogue(actor, 0xD07, 1);
                actor->unk64_20 = TRUE;
            }
        } else {
            actor->unk64_20 = FALSE;
        }
        ml_vec3f_assign_value(min, 0.0f, 0.0f, -700.0f);
        ml_vec3f_assign_value(max, 500.0f, 1500.0f, 700.0f);
        ml_vec3f_add(min, actor->actorDataf);
        ml_vec3f_add(max, actor->actorDataf);
        if (ml_vec3f_within_bounds(min, max, playerPosition)) {
            if (!actor->unk64_19) {
                chtimetable_startDialogue(actor, 0xD07, 1);
                actor->unk64_19 = TRUE;
            }
        } else {
            actor->unk64_19 = FALSE;
        }
    }
    if (actor->unk70_10 == 1 && _subaddiedialog_isPlayerPressingButtonInRange(actor->position, 0xFA, 0x3C, 0)) {
        chtimetable_startDialogue(actor, 0, 9);
    }
}

s32 chtimetable_eventHandler(Actor *actor, s32 event, s32 arg2) {
    s32 pad;
    s32 sp18;

    switch (event) {
        case 0x2E:
            actor->unk74_30 = FALSE;
            switch (((Struct_chtimetable_eh_arg2 *)&arg2)->unk0) {
                case 0xD06:
                    if (((Struct_chtimetable_eh_arg2 *)&arg2)->unk2 == 1) {
                        sp18 = chtimetable_getNextMap();
                        chtimetable_startCutscene(actor, sp18, map_getCurrent());
                    }
                    break;
                case 0xCF5:
                case 0xCF6:
                case 0xCF7:
                case 0xCF8:
                case 0xCF9:
                case 0xCFA:
                case 0xCFB:
                    sp18 = chtimetable_getNextMap();
                    if (chtimetable_isAvailable(actor, sp18, map_getCurrent())) {
                        chtimetable_startDialogue(actor, 0xD06, 0x48);
                        break;
                    }
                    /* fallthrough */
                case 0xCF4:
                    func_800C0850();
                    break;
            }
            break;
        case 0x52:
            _gcdialogcamera_setScaledView(D_808007BC_chtimetable, actor->scale);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chtimetable_getActorData()
{
    return &D_808007CC_chtimetable;
}
