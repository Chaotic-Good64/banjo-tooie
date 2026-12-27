#include "common.h"
#include "gameflags.h"
#include "core2/1EDB4D0.h"

typedef struct {
    u8 pad0[0x6];
    u16 unk6;
} Struct_chbkcart_mem;
typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chbkcart_arg2;

void actorMarker_mark_delete(ActorMarker *);
void _chbounce_setSpawnYaw(f32);
s32 player_isCachedWithinHorizontalRange(f32 *, s32);
f32 player_getCharacterYawFromActor(Actor *, u32);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
s32 func_80103140(Actor *, u16, u16);
void *actor_getAdditionalMem(Actor *, u32);
s32 actor_isWithinHorizontalRangeOfPlayer(f32 *, s32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void player_easeActorYawToward(Actor*);
s32 _subaddierouteDll_isUpdateFrame(Actor *);
s32 player_getDistanceSqFromActor(Actor *);
u32 character_getActiveIndex(void);
void _subaddierouteDll_updateRandomYaw(Actor *, void *, s32, u32, f32, s32, s32);
s32 _subaddierouteDll_findOpenRouteDirection(Actor *, void *, f32, f32, f32, s32);
void _subaddierouteDll_updateIdealYaw(Actor *, void *, s32, f32, f32, f32);
f32 time_getDelta(void);
f32 ml_moveTowards_f(f32, f32, f32);
void actor_setAnimDurationByDistance(Actor*, Struct_801026CC, f32);
f32 actor_getAnimTimer(Actor *);
void actor_moveWithScale(Actor *, u32, f32);
s32 actor_findReachedAnimTime(Actor *, f32 *);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
void _subaddiefade_startFadeOut(Actor *);
void func_80108B04(Actor *, u32);
s32 actor_disableCollision(Actor *);
void _subaddierouteDll_cacheRouteNodes(Actor *);
Actor *chbounce_spawnItemBundle(s32 bundleId, f32 position[3], s32 propId);
s32 actor_enableCollision(Actor *);
void _gcdialogcamera_setFocusPosition(f32 *);
void _gcdialogcamera_setScaledView(f32 *, f32);
void _subaddierouteDll_initSearchResult(Actor *, void *, f32 *);
void func_80102424(Actor *, s32);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chbkcart_Anim;

void chbkcart_update(Actor *actor);
void chbkcart_init(Actor *this);
s32 chbkcart_eventHandler(Actor *actor, s32 event, Struct_chbkcart_arg2 arg2);

Struct_chbkcart_Anim D_80800800_chbkcart[5] = {
    { 0.0f, 0, 0 },
    { 1.0f, 0x49F, 68 },
    { 0.75f, 0x49E, 0 },
    { 1.5f, 0x49F, 74 },
    { 1.5f, 0x49F, 74 },
};

f32 D_80800828_chbkcart[12] = {
    0.0f, 0.2f, 0.15f, 1.0f, 0.35f, 0.8f, 0.5f, 0.2f,
    0.65f, 1.0f, 0.85f, 0.8f,
};

f32 D_80800858_chbkcart[3] = { 0.0f, 0.5f, -1.0f };
Struct_801026CC D_80800864_chbkcart = { 1.5f, -0.00235f, 0.3f };
f32 D_80800870_chbkcart[4] = { 100.0f, 100.0f, 50.0f, 50.0f };

ActorData D_80800880_chbkcart = {
    /*0x0*/ 0x357,
    /*0x2*/ 0x51A,
    /*0x4*/ 0x910,
    /*0x6*/ 2,
    /*0x8*/ D_80800800_chbkcart,
    /*0xC*/ chbkcart_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1388,
    /*0x1A*/ 0,
    /*0x1C*/ 0.6f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x305,
    /*0x26*/ 0x321,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0xC,
    /*0x32*/ 0,
    /*0x34*/ chbkcart_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8002,
    /*0x3E*/ 0x1414,
    /*0x40*/ chbkcart_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chbkcart_init(Actor *this) {
    switch (this->unk74_7 - 0x32) {
        case 0:
            if (inventory_getValue(0x53) || flag_getValue(FLAG_3E2_UNK)) {
                actorMarker_mark_delete(this->marker);
                return;
            }
            break;
        case 1:
            if (flag_getValue(FLAG_3E3_SNS_EGG_ACQUIRED_BLUE) || flag_getValue(FLAG_3E4_SNS_EGG_HATCHED_BLUE)) {
                actorMarker_mark_delete(this->marker);
                return;
            }
            break;
        case 2:
            if (flag_getValue(FLAG_3E5_SNS_EGG_ACQUIRED_PINK) || flag_getValue(FLAG_3E6_SNS_EGG_HATCHED_PINK)) {
                actorMarker_mark_delete(this->marker);
                return;
            }
            break;
    }
    _subaddierouteDll_initSearchResult(this, actor_getAdditionalMem(this, 0), this->position);
    if (!flag_getValue(FLAG_342_FTT_BK_CART)) {
        func_80102424(this, 1);
    } else {
        func_80102424(this, 2);
    }
}

void chbkcart_update(Actor *actor) {
    Struct_chbkcart_mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 1:
            if (actor_isWithinHorizontalRangeOfPlayer(actor->position, 0x258) && !actor->unk74_30) {
                _subaddiedialog_show(actor->marker, 0x154B, 0xF, actor->position, 0x6F);
                actor->unk74_30 = TRUE;
            }
            player_easeActorYawToward(actor);
            if (flag_getValue(FLAG_342_FTT_BK_CART)) {
                func_80102424(actor, 2);
            }
            break;
        case 2:
            if (!actor->unk7A_2) {
                if (_subaddierouteDll_isUpdateFrame(actor)) {
                    if (actor_isWithinActiveRegion(actor) || player_getDistanceSqFromActor(actor) < 1000000.0f) {
                        actor->unk54 = player_getCharacterYawFromActor(actor, character_getActiveIndex()) - 180.0f;
                    } else {
                        _subaddierouteDll_updateRandomYaw(actor, mem, (s32)actor->actorDataf[4], 0x3F, 0.4f, 0x14, 0x28);
                    }
                    _subaddierouteDll_findOpenRouteDirection(actor, mem, actor->rotation[1], actor->unk54, 200.0f, 0x4803);
                    actor->actorDataf[4] = mem->unk6;
                }
                _subaddierouteDll_updateIdealYaw(actor, mem, (s32)actor->actorDataf[4], 0.15f, 8.0f, 200.0f);
                if (player_isCachedWithinHorizontalRange(actor->position, 0x5DC)) {
                    actor->actorDataf[5] = 400.0f;
                } else {
                    actor->actorDataf[5] = 150.0f;
                }
                actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], actor->actorDataf[5], time_getDelta() * 300.0f);
                actor_setAnimDurationByDistance(actor, D_80800864_chbkcart, actor->actorDataf[3]);
                actor_moveWithScale(actor, 0x305425, func_800F3780(actor_getAnimTimer(actor), D_80800828_chbkcart, 6));
                if (actor_findReachedAnimTime(actor, D_80800858_chbkcart)) {
                    sfxsource_playPackedAtPosition(0xBFCFA447, actor->position, 0x4B000FA);
                }
            }
            break;
        case 3:
            if (actor_isAnimAt(actor, 0.58f)) {
                sfxsource_playPackedAtPosition(0xBFD77447, actor->position, 0x4B000FA);
            } else if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 2);
            }
            break;
        case 4:
            if (actor_isAnimAt(actor, 0.58f)) {
                sfxsource_playPackedAtPosition(0xBFD77447, actor->position, 0x4B000FA);
            } else if (actor_isAnimStopped(actor)) {
                _subaddiefade_startFadeOut(actor);
            }
            break;
    }
}

s32 chbkcart_eventHandler(Actor *actor, s32 event, Struct_chbkcart_arg2 arg2) {
    Actor *item;

    switch (event) {
        case 0x40:
            if (!actor->unk7A_2) {
                func_80102424(actor, 4);
                _chbounce_setSpawnYaw(player_getCharacterYawFromActor(actor, character_getActiveIndex()) + 210.0f);
                actor = _chbounce_spawnFromActor(0x13, (s32)actor);
                func_80108B04(actor, 0);
                actor_disableCollision(actor);
                sfxsource_playPackedAtPosition(0x7FFB5C16, actor->position, 0x4B000FA);
            }
            return 1;
        case 0x3F:
            if (!actor->unk7A_2) {
                func_80102424(actor, 3);
                sfxsource_playPackedAtPosition(0x7FFB5C16, actor->position, 0x4B000FA);
            }
            return 1;
        case 0x95:
            _subaddierouteDll_cacheRouteNodes(actor);
            return 1;
        case 0x3D:
            _chbounce_setSpawnYaw(player_getCharacterYawFromActor(actor, character_getActiveIndex()) + 150.0f);
            switch (actor->unk74_7 - 0x32) {
                case 0:
                    item = _chbounce_spawnItemBundle(0x14, actor->position, 0x513);
                    item->rotation[0] = 90.0f;
                    item->scale = 0.5f;
                    break;
                case 1:
                    item = _chbounce_spawnItemBundle(0x12, actor->position, 0x517);
                    func_80103140(item, 0x975, actor->marker->unk16);
                    func_80102424(item, 1);
                    break;
                case 2:
                    item = _chbounce_spawnItemBundle(0x12, actor->position, 0x517);
                    func_80103140(item, 0x974, actor->marker->unk16);
                    func_80102424(item, 1);
                    break;
            }
            actor_enableCollision(item);
            return 1;
        case 0x2E:
            flag_setValueTrue(FLAG_342_FTT_BK_CART);
            func_80102424(actor, 2);
            return 1;
        case 0x52:
            _gcdialogcamera_setFocusPosition(actor->position);
            _gcdialogcamera_setScaledView(D_80800870_chbkcart, actor->scale);
            return 3;
        default:
            return 0;
    }
}

ActorData* chbkcart_getActorData()
{
    return &D_80800880_chbkcart;
}
