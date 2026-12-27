#include "common.h"
#include "gameflags.h"

typedef struct {
    f32 unk0[5];
} Struct_chbeanstalkseed_times;
typedef struct {
    f32 unk0[3];
} Struct_chbeanstalkseed_vec3;

s32 actor_findReachedAnimTime(Actor *, f32 *);
void *actor_resizeAdditionalMem(Actor *, u32, u32);
s32 _subaddieitem_updateInteraction(Actor *, f32 *, void *);
void _subaddieitem_init(Actor *, u32, s32, s32);
void _subaddieitem_lockControls(Actor *);
Actor *actor_getOrAllocAdditionalMem(Actor *, s32, s32);
Actor *_subaddiefind_findActorByPropId(s32, s32);
f32 rand_fBounded(f32, f32);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
void func_80101FDC(Actor *, u32);
void *actor_getAdditionalMem(Actor *, u32);
void actorMarker_mark_delete(ActorMarker *);
void player_pushOutOfActorSphere(Actor *);
s32 timer_reachedValueInc(f32 *, f32);
f32 ml_remainder_f(f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_80013970(f32);
void gcsfx_playPacked(u32);
void player_getCachedCoords(f32 *);
int ml_vec3f_within_horizontal_distance(f32 *, f32, f32 *);
void _subaddieDll_entrypoint_4(Actor *, u32);
u32 character_getActiveIndex(void);
void character_startPoleClimb(u32, f32*, f32*, f32, s32, s32);
void func_800DF830(s32);
void *asset_load(s32);
void *modelRender_drawModelToBuffer(GraphicsBuffers *, f32 *, f32 *, f32, f32 *, s32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 func_80103140(Actor *, u32, u16);
void ml_vec3f_copy(f32 *, f32 *);

s32 chbeanstalkseed_isPlayerEligible();
void chbeanstalkseed_setState(Actor *arg0, s32 arg1);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chbeanstalkseed_Anim;

void chbeanstalkseed_actor40D_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chbeanstalkseed_actor40D_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chbeanstalkseed_actor40D_eventHandler(Actor *this, s32 event, s32 arg2);
void chbeanstalkseed_actor480_update(Actor *actor);
void chbeanstalkseed_actor480_draw(Actor *actor, GraphicsBuffers *gfx);
s32 chbeanstalkseed_actor480_eventHandler(Actor *actor, s32 arg1, s32 arg2);

Struct_chbeanstalkseed_Anim D_80800BD0_chbeanstalkseed[2] = {
    { 0.0f, 0, 0 },
    { 3.93f, 0x1FC, 1 },
};

Struct_chbeanstalkseed_times D_80800BE0_chbeanstalkseed = { { 0.07f, 0.2f, 0.57f, 0.7f, -1.0f } };
Struct_chbeanstalkseed_vec3 D_80800BF4_chbeanstalkseed = { { 0.37f, 0.87f, -1.0f } };

ActorData D_80800C00_chbeanstalkseed = {
    /*0x0*/ 0x127,
    /*0x2*/ 0x40D,
    /*0x4*/ 0x8CF,
    /*0x6*/ 1,
    /*0x8*/ D_80800BD0_chbeanstalkseed,
    /*0xC*/ chbeanstalkseed_actor40D_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x3E8,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x80,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chbeanstalkseed_actor40D_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2400,
    /*0x40*/ chbeanstalkseed_actor40D_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chbeanstalkseed_vec3 D_80800C48_chbeanstalkseed = { { 0.0f, 0.0f, 0.0f } };

ActorData D_80800C54_chbeanstalkseed = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x480,
    /*0x4*/ 0x8DD,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chbeanstalkseed_actor480_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chbeanstalkseed_actor480_draw,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x421,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0x2402,
    /*0x40*/ chbeanstalkseed_actor480_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chbeanstalkseed_actor40D_init(Actor *arg0) {
    if (flag_getValue(((u32)*(u16 *)((u8 *)arg0 + 0x76) >> 7) + 0x33D)) {
        actorMarker_mark_delete(*(s32 *)arg0);
    }
}

void chbeanstalkseed_actor40D_update(Actor *actor) {
    Struct_chbeanstalkseed_times sp2C = D_80800BE0_chbeanstalkseed;
    Struct_chbeanstalkseed_vec3 sp20 = D_80800BF4_chbeanstalkseed;

    if (actor_findReachedAnimTime(actor, sp2C.unk0)) {
        sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0xDABF0, actor->position, 0x3E800FA);
    } else if (actor_findReachedAnimTime(actor, sp20.unk0)) {
        sfxsource_playPackedAtPosition((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0xDACD5, actor->position, 0x3E800FA);
    }
}

s32 chbeanstalkseed_actor40D_eventHandler(Actor *this, s32 event, s32 arg2) {
    if (event == 0x3E) {
        flag_setValueTrue(this->unk74_7 + 0x33D);
        func_800FC6B0(0);
        inventory_incrementValue(0x50);
        if (!flag_getValue(FLAG2_6BE_UNK) && character_getTransform(character_getActiveIndex()) == 1) {
            _subaddiedialog_show(this->marker, 0x1430, 6, this->position, 0xC);
            flag_setValueTrue(FLAG2_6BE_UNK);
        }
        actorMarker_mark_delete(this->marker);
        return 1;
    }
    return 0;
}

ActorData* chbeanstalkseed_actor40D_getActorData()
{
    return &D_80800C00_chbeanstalkseed;
}

s32 chbeanstalkseed_isPlayerEligible() {
    if (actor_isWithinActiveRegion() == 0) {
        return 0;
    }
    if (inventory_getValue(0x50) == 0) {
        return 0;
    }
    if (character_includedInTransformMask(character_getActiveIndex(), 0x201) == 0) {
        return 0;
    }
    if (character_isFlying(character_getActiveIndex()) != 0) {
        return 0;
    }
    if (character_isInState(character_getActiveIndex()) != 0) {
        return 0;
    }
    return 1;
}

void chbeanstalkseed_actor480_update(Actor *actor) {
    Actor *seed;
    Actor *hole;
    s32 i;
    f32 sum;
    f32 thickness;
    f32 phase;
    f32 sp5C[3];

    switch (actor->unk70_10) {
        case 1:
            if (chbeanstalkseed_isPlayerEligible(actor)) {
                seed = actor_getOrAllocAdditionalMem(actor, 1, 0x14);
                _subaddieitem_init(seed, 0x481, 0x3E8, 0);
                _subaddieitem_lockControls(seed);
                func_80101FDC(actor, 2);
            }
            break;
        case 2:
            if (_subaddieitem_updateInteraction(actor, actor->position, actor_getAdditionalMem(actor, 1))) {
                hole = _subaddiefind_findActorByPropId(0x481, 0);
                if (hole != NULL) {
                    actor->rotation[1] = hole->rotation[1];
                    actorMarker_mark_delete(hole->marker);
                }
                chbeanstalkseed_setState(actor, 3);
                actor_resizeAdditionalMem(actor, 1, 0);
            }
            break;
        case 3:
            player_pushOutOfActorSphere(actor);
            break;
        case 4:
            if (timer_reachedValueInc(&actor->unk58, 6.0f)) {
                chbeanstalkseed_setState(actor, 5);
                break;
            }
            sum = 0.00001f;
            for (i = 0; i < 8; i++) {
                if (actor->unk58 < 0.75f * i) {
                    continue;
                }
                if (actor->unk58 > 0.75f * (i + 1)) {
                    sum += 0.125f;
                } else {
                    phase = ml_remainder_f(actor->unk58, 0.75f);
                    sum += func_80013970(ml_map_f(phase, 0.0f, 0.75f, 0.0f, 90.0f)) * 0.125f;
                }
            }
            actor->actorDataf[3] = actor->unk54;
            actor->unk54 = sum;
            actor->scale = ml_map_f(actor->unk58, 0.0f, 6.0f, 0.0f, 1.0f) * sum;
            if (ml_remainder_f(actor->actorDataf[3], 0.125f) > ml_remainder_f(actor->unk54, 0.125f) && actor->unk58 < 5.8f) {
                gcsfx_playPacked((((u32)(ml_map_f(actor->unk58, 0.0f, 6.0f, 0.5f, 1.0f) * 1023.0f) & 0x7FF) << 21) + 0x1B5C1D);
            }
            break;
        case 5:
            player_getCachedCoords(sp5C);
            if (ml_vec3f_within_horizontal_distance(sp5C, actor->scale * 150.0f, actor->position) && actor->position[1] < sp5C[1] && sp5C[1] <= actor->actorDataf[5]) {
                _subaddieDll_entrypoint_4(actor, 1);
                thickness = ml_map_f(sp5C[1], actor->position[1], actor->actorDataf[5], 100.0f, 75.0f) * actor->scale;
                character_startPoleClimb(character_getActiveIndex(), actor->position, &actor->actorDataf[4], thickness, 1, 1);
            } else {
                _subaddieDll_entrypoint_4(actor, 0);
            }
            break;
    }
}

void chbeanstalkseed_setState(Actor *arg0, s32 arg1) {
    switch (arg1) {
        case 1:
            arg0->unk64_16 = FALSE;
            break;
        case 3:
            arg0->unk64_16 = TRUE;
            func_80103140(arg0, 0x8CF, arg0->marker->unk16);
            flag_setValueTrue(arg0->unk74_7 + 0x323);
            break;
        case 4:
            _subaddieDll_entrypoint_4(arg0, 1);
            func_80103140(arg0, 0x8DD, arg0->marker->unk16);
            arg0->unk58 = 0.0f;
            arg0->scale = 0.01f;
            _capod_entrypoint_13(arg0->marker, NULL, arg0->unk74_7 * 2 - 0x58, 0x6810);
            arg0->unk54 = 1.0f;
            gcsfx_playPacked(0x3FFB5C1D);
            break;
        case 5:
            flag_setValueTrue(arg0->unk74_7 + 0x325);
            _subaddieDll_entrypoint_4(arg0, 0);
            arg0->scale = 1.0f;
            actor_enableMarkerCollision(arg0);
            break;
    }
    func_80102424(arg0, arg1);
}

void chbeanstalkseed_actor480_draw(Actor *actor, GraphicsBuffers *gfx) {
    switch (actor->unk70_10) {
        case 1:
        case 2:
            break;
        case 4:
            func_80101870(actor, gfx);
            if (actor->unk7C_12) {
                Struct_chbeanstalkseed_vec3 rotation = D_80800C48_chbeanstalkseed;

                func_800DF830(1);
                modelRender_drawModelToBuffer(gfx, actor->position, rotation.unk0, 1.0f, NULL, asset_load(0x8CF));
            }
            break;
        default:
            func_80101870(actor, gfx);
            break;
    }
}

s32 chbeanstalkseed_actor480_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xB:
            _capod_entrypoint_14();
            event_sendToActorsOfType(0x40E, 0x4C, 0);
            return 4;
        case 0x4B:
            if (actor->unk70_10 == 3) {
                chbeanstalkseed_setState(actor, 4);
                return 1;
            }
            return 0;
        case 0x95:
            ml_vec3f_copy(&actor->actorDataf[4], actor->position);
            actor->actorDataf[5] += 2412.0f * actor->scale * 0.8f;
            if ((s32)actor->unk74_7 >= 0x33 || (s32)actor->unk74_7 < 0x35) {
                if (flag_getValue(actor->unk74_7 + 0x325)) {
                    chbeanstalkseed_setState(actor, 5);
                    return 1;
                }
                if (flag_getValue(actor->unk74_7 + 0x323)) {
                    chbeanstalkseed_setState(actor, 3);
                    return 1;
                }
                chbeanstalkseed_setState(actor, 1);
            }
            return 1;
        default:
            return 0;
    }
}

ActorData* chbeanstalkseed_actor480_getActorData()
{
    return &D_80800C54_chbeanstalkseed;
}
