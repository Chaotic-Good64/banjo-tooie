#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x78];
    u32 unk78_6 : 26;
    u32 unk78_5 : 1;
    u32 unk78_4 : 1;
    u32 unk78_3 : 1;
    u32 unk78_0 : 3;
} Struct_chhoney_46C;

extern u8 D_8012762C;
extern s32 D_80127194;

void actor_stopAnimation(s32);
s32 _subaddiefind_findActorsByPropIds(void *, Actor **, s32);
void actorMarker_mark_delete(ActorMarker *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void sfxsource_setSoundListPitch(f32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
f32 time_getDelta(void);
s32 activePlayer_getMaxHealth();
s32 rand_iBounded(s32, s32);
void actor_startAnimation(s32);
s32 actor_enableCollision(Actor *);
s32 player_isCachedWithinRange(f32 *, s32);
void activePlayer_setHealthHudVisible(u32);
s32 activePlayer_isBButtonPressed();
s32 controller_getButtonFrames(u8, s32);
s32 meter_isEmpty(s32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
void gcsfx_playWithPitch(s32, f32, s32);
s32 map_hasSectionFlag(s32);
s32 timer_reachedZero(f32 *);
void _subaddiefade_startFadeOut(Actor *);
void func_80101FDC(Actor*, u32);
s32 _subaddiedialog_show(ActorMarker*, u32, u32, f32*, u32);
void func_80090708(s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
void hud_setItemFlag(s32, s32);
s32 activePlayer_getCurrentHealth();
void _subaddieDll_entrypoint_4(Actor *, u32);
s32 actor_setCollision(Actor *, s32);
void timedFunc_set_2(f32, void (*)(s32, s32), s32, s32);
s32 flag_getAndSetValue(s32, s32);
void _sudialog_showProgressDialog(s32, s32);
void _fxsparkle_spawnAtPosition(f32 *, u32);
s32 func_800F4B4C(s32);
void activePlayer_incrementCurrentHealth(void);
void soundEffect_play(s32);
void actor_mark_delete(Actor *);
s32 actor_disableCollision(Actor *);
void actor_setFlags(Actor *, s32);
void actor_updateAnimation(Actor *, s32, s32);
void modelRender_setAppendageVisibility(s32, s32);
s32 _subaddieskeleton_getBonePosition(Actor *, s32, f32[3]);
void _fxtwinkle_spawnGold(f32 *);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
f32 rand_fBounded(f32, f32);
int rand_percentChance(f32);

f32 chhoney_getHealthScale(void);
void chhoney_setState(Actor *arg0, s32 arg1);
void chhoney_collectHoney(Actor *arg0, ActorMarker *arg1);
void chhoney_removeOldestHoney(Actor *actor);
void chhoney_spawnHoneyTwinkles(Actor *arg0);
void chhoney_playHealthSound(Actor *actor, s32 health);
void chhoney_randomizePlayerHealth(Actor *actor, s32 arg1);
void chhoney_cyclePlayerHealth(Actor *actor);
s32 chhoney_updateFade(Actor *actor);

void chhoney_update(Actor *actor);
void func_80105834(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void chhoney_free(Actor *actor);
void *func_80108ED0();
void chhoney_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chhoney_eventHandler(Actor *actor, s32 event, s32 arg2);

s16 D_80801020_chhoney[4] = { 553, 406, 407, -1 };
s32 D_80801028_chhoney[4] = { 0x00130657, 0x00162710, 0x01220002, 0x001D0000 };
u32 D_80801038_chhoney[4] = { 0x00130679, 0x00164650, 0x000105DC, 0x09C40000 };

ActorData D_80801048_chhoney = {
    /*0x0*/ 0x55,
    /*0x2*/ 0x229,
    /*0x4*/ 0x704,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chhoney_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 1.8f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0,
    /*0x28*/ chhoney_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chhoney_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8200,
    /*0x3E*/ 0x7050,
    /*0x40*/ chhoney_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801090_chhoney = {
    /*0x0*/ 0x22B,
    /*0x2*/ 0x196,
    /*0x4*/ 0x705,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chhoney_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 1.8f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x40A0,
    /*0x26*/ 0,
    /*0x28*/ chhoney_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chhoney_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8200,
    /*0x3E*/ 0x7050,
    /*0x40*/ chhoney_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808010D8_chhoney = {
    /*0x0*/ 0x22C,
    /*0x2*/ 0x197,
    /*0x4*/ 0x705,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chhoney_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0xBB8,
    /*0x1A*/ 0,
    /*0x1C*/ 1.8f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x40A0,
    /*0x26*/ 0,
    /*0x28*/ chhoney_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chhoney_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8200,
    /*0x3E*/ 0x7050,
    /*0x40*/ chhoney_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 chhoney_getHealthScale(void) {
    switch (D_8012762C) {
    case 19:
        return 1.0f;
    case 16:
        return 0.7999878f;
    case 15:
        return 0.59999084f;
    case 18:
        return 0.3999939f;
    case 20:
        return 0.2999878f;
    case 21:
        return 0.19999695f;
    case 22:
        return 0.099990845f;
    case 23:
        return 0.07499695f;
    case 24:
        return 0.049987793f;
    case 25:
        return 0.049987793f;
    case 26:
        return 0.7999878f;
    default:
        return 0.0f;
    }
}

void chhoney_setState(Actor *arg0, s32 arg1) {
    if (arg0->unk70_10 == 2 || arg0->unk70_10 == 3) {
        arg0->actorDataf[3] = 0.0f;
    }
    func_80101FDC(arg0, arg1);
    switch (arg0->unk70_10) {
        case 7:
            _subaddiedialog_show(arg0->marker, 0xCE6, 0xC, arg0->position, 0);
            break;
        case 8:
            _subaddiedialog_show(arg0->marker, 0xCE7, 0xC, arg0->position, 0);
            break;
        case 3:
            func_80090708(2);
            func_800CE8D8(6, 10.0f, 0xA);
            func_800CE88C(6, 1);
            hud_setItemFlag(0, 1);
            arg0->unk58 = arg0->actorDataf[5];
            break;
        case 2:
            func_80090708(2);
            func_800CE8D8(6, 10.0f, 0xA);
            func_800CE88C(6, 1);
            hud_setItemFlag(0, 1);
            arg0->unk58 = arg0->actorDataf[5];
            break;
        case 5:
        case 6:
            arg0->unk58 = 0.0f;
            break;
        case 4:
            hud_setItemFlag(0, 0);
            arg0->unk6C_0 = activePlayer_getCurrentHealth();
            activePlayer_setCurrentHealth(0);
            arg0->unk58 = 0.2f;
            break;
    }
}

void chhoney_init(Actor *this) {
    this->unk54s = func_8001211C();
    this->actorDataf[4] = 20.0f;
    _subaddieDll_entrypoint_4(this, !this->unk7A_5);
    this->scale = 0.5f;
    switch (this->marker->unk24_22) {
        case 0x55:
            this->unk79_4 = 0;
            break;
        case 0x22C:
            this->unk79_4 = 2;
            this->actorDataf[5] = chhoney_getHealthScale();
            break;
        case 0x22B:
            this->unk79_4 = 1;
            this->actorDataf[5] = chhoney_getHealthScale();
            break;
    }
    actor_setCollision(this, flag_getValue(FLAG2_64C_UNK));
}

void chhoney_collectHoney(Actor *arg0, ActorMarker *arg1) {
    if (func_800F4B4C(arg1->unk18_5)) {
        switch (arg0->unk79_4) {
        case 0:
            timedFunc_set_2(0.75f, _sudialog_showProgressDialog, 0x2F, 0);
            activePlayer_incrementCurrentHealth();
            soundEffect_play(8);
            actor_mark_delete(arg0);
            break;
        case 2:
            soundEffect_play(0x81);
            if (!flag_getAndSetValue(FLAG_40E_FTT_SKILL_STOP_HONEYCOMB, 1)) {
                chhoney_setState(arg0, 8);
            } else {
                chhoney_setState(arg0, 3);
            }
            break;
        case 1:
            soundEffect_play(0x80);
            if (!flag_getAndSetValue(FLAG_40D_UNK, 1)) {
                chhoney_setState(arg0, 7);
            } else {
                chhoney_setState(arg0, 2);
            }
            break;
        }
        _fxsparkle_spawnAtPosition(arg0->position, 1);
        actor_disableCollision(arg0);
        arg0->unk64_16 = 0;
        arg0->unk74_20 = 0;
    }
}

s32 chhoney_eventHandler(Actor *actor, s32 event, s32 arg2) {
    switch (event) {
        case 0x3E:
            actor->unk79_0 = 0;
            chhoney_collectHoney(actor, (ActorMarker *)arg2);
            break;
        case 0x2E:
            switch (*(s16 *)&arg2) {
                case 0xCE6:
                    chhoney_setState(actor, 2);
                    break;
                case 0xCE7:
                    chhoney_setState(actor, 3);
                    break;
            }
            break;
        case 0x1F:
            actor_updateAnimation(actor, ((Struct_chhoney_46C *)actor)->unk78_3 ? 2 : 3, arg2);
            if (actor->marker->unk24_22 != 0x55) {
                modelRender_setAppendageVisibility(3, actor->unk79_4);
            }
            break;
        case 0x95:
            actor->unk64_19 = FALSE;
            actor->unk64_20 = 1 - ((Struct_chhoney_46C *)actor)->unk78_3;
            actor_setFlags(actor, 0x44);
            switch (actor->marker->unk24_22) {
                case 0x55:
                case 0x22B:
                case 0x22C:
                    if (!((Struct_chhoney_46C *)actor)->unk78_5) {
                        if (++D_80127194 >= 11) {
                            chhoney_removeOldestHoney(actor);
                        }
                    }
                    break;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chhoney_free(Actor *actor) {
    D_80127194--;
    if (actor->unk64_19) {
        actor_stopAnimation(actor->unk64_20 ? 2 : 3);
    }
}

void chhoney_removeOldestHoney(Actor *actor) {
    Actor *found[14];
    s32 i;
    Actor *oldest;
    ActorMarker *marker;
    s32 oldestTime;
    s32 count;
    s32 time;
    Actor *other;

    marker = NULL;
    if (&oldest) {}
    oldestTime = func_8001211C();
    count = _subaddiefind_findActorsByPropIds(D_80801020_chhoney, found, 14);
    for (i = 0; i < count; i++) {
        other = found[i];
        if (actor != other) {
            time = other->unk54s;
            if (time <= oldestTime && other->unk64_16) {
                marker = other->marker;
                oldestTime = time;
                oldest = other;
            }
        }
    }
    if (marker == NULL) {
        marker = found[0]->marker;
        oldest = found[0];
    }
    _fxsparkle_spawnAtPosition(oldest->position, 0);
    actorMarker_mark_delete(marker);
}

void chhoney_spawnHoneyTwinkles(Actor *arg0) {
    s32 i;
    f32 sp60[3];

    switch (arg0->marker->unk24_22) {
        case 0x55:
            break;
        case 0x22B:
        case 0x22C:
            if (arg0->unk7C_12) {
                for (i = 0; i != 4; i++) {
                    if (rand_percentChance(0.03f)) {
                        _subaddieskeleton_getBonePosition(arg0, 1, sp60);
                        ml_translateAngleDist_3D(sp60, rand_fBounded(0.0f, 360.0f), rand_fBounded(0.0f, 360.0f), 50.0f);
                        _fxtwinkle_spawnGold(sp60);
                    }
                }
            }
            break;
    }
}

void chhoney_playHealthSound(Actor *actor, s32 health) {
    if (actor->actorDataf[6] <= 0.0f) {
        sfxsource_setSoundListPitch(ml_map_f(health, 1.0f, 10.0f, 0.8f, 1.5f));
        _subaddieaudioquick_playSound(actor, actor->position, D_80801028_chhoney);
        actor->actorDataf[6] = 0.1f;
    }
}

void chhoney_randomizePlayerHealth(Actor *actor, s32 arg1) {
    f32 delta;
    s32 maxHealth;
    s32 currentHealth;
    s32 health;

    if (&arg1) {}
    delta = time_getDelta();
    actor->unk58 -= delta;
    actor->actorDataf[6] -= delta;
    if (actor->unk58 <= 0.0f) {
        maxHealth = activePlayer_getMaxHealth() + 1;
        currentHealth = activePlayer_getCurrentHealth();
        health = rand_iBounded(1, maxHealth);
        while (health == currentHealth) {
            health = rand_iBounded(1, maxHealth);
        }
        activePlayer_setCurrentHealth(health);
        chhoney_playHealthSound(actor, health);
        actor->unk58 = actor->actorDataf[5];
    }
}

void chhoney_cyclePlayerHealth(Actor *actor) {
    f32 delta;
    s32 health;

    delta = time_getDelta();
    actor->unk58 -= delta;
    actor->actorDataf[6] -= delta;
    if (actor->unk58 <= 0.0f) {
        health = activePlayer_getCurrentHealth() + 1;
        if (activePlayer_getMaxHealth() < health) {
            health = 1;
        }
        activePlayer_setCurrentHealth(health);
        chhoney_playHealthSound(actor, health);
        actor->unk58 = actor->actorDataf[5];
    }
}

void chhoney_update(Actor *actor) {
    f32 delta;
    s32 maxHealth;
    s32 health;

    chhoney_updateFade(actor);
    if (actor->unk64_20 != ((Struct_chhoney_46C *)actor)->unk78_3) {
        if (((Struct_chhoney_46C *)actor)->unk78_3) {
            if (actor->unk64_19) {
                actor_stopAnimation(3);
            }
            actor_startAnimation(2);
        } else {
            if (actor->unk64_19) {
                actor_stopAnimation(2);
            }
            actor_startAnimation(3);
        }
        actor->unk64_20 = ((Struct_chhoney_46C *)actor)->unk78_3;
        actor->unk64_19 = TRUE;
    }
    delta = time_getDelta();
    maxHealth = activePlayer_getMaxHealth();
    switch (actor->unk70_10) {
        case 1:
            if (maxHealth == 0) {
                actor_disableCollision(actor);
            } else {
                actor_enableCollision(actor);
            }
            if ((actor->marker->unk24_22 == 0x22B || actor->marker->unk24_22 == 0x22C) && player_isCachedWithinRange(actor->position, 500) && maxHealth) {
                activePlayer_setHealthHudVisible(1);
            }
            chhoney_spawnHoneyTwinkles(actor);
            break;
        case 7:
            activePlayer_setHealthHudVisible(1);
            break;
        case 2:
            activePlayer_setHealthHudVisible(1);
            chhoney_randomizePlayerHealth(actor, 1);
            if (activePlayer_isBButtonPressed() && controller_getButtonFrames(0, 1)) {
                func_800CE88C(6, 0);
                chhoney_setState(actor, 5);
            } else if (meter_isEmpty(6)) {
                chhoney_setState(actor, 5);
            }
            break;
        case 8:
            activePlayer_setHealthHudVisible(1);
            break;
        case 3:
            activePlayer_setHealthHudVisible(1);
            chhoney_cyclePlayerHealth(actor);
            if (activePlayer_isBButtonPressed() && controller_getButtonFrames(0, 1)) {
                func_800CE88C(6, 0);
                chhoney_setState(actor, 5);
            } else if (meter_isEmpty(6)) {
                chhoney_setState(actor, 5);
            }
            break;
        case 5:
            activePlayer_setHealthHudVisible(1);
            hud_setItemFlag(0, 1);
            actor->unk58 += delta * 4.0f;
            if (actor->unk58 > 0.2f) {
                actor->actorDataf[3] += 1.0f;
                if (actor->actorDataf[3] > 10.0f) {
                    chhoney_setState(actor, 4);
                } else {
                    chhoney_setState(actor, 6);
                }
            }
            _subaddieaudioloop_update(actor, actor->position, 1, D_80801038_chhoney);
            break;
        case 6:
            activePlayer_setHealthHudVisible(1);
            hud_setItemFlag(0, 2);
            actor->unk58 += delta * 4.0f;
            if (actor->unk58 > 0.2f) {
                chhoney_setState(actor, 5);
            }
            _subaddieaudioloop_update(actor, actor->position, 1, D_80801038_chhoney);
            break;
        case 4:
            activePlayer_setHealthHudVisible(1);
            actor->unk58 -= time_getDelta();
            if (actor->unk58 <= 0.0f) {
                health = activePlayer_getCurrentHealth();
                actor->unk58 = 0.2f;
                health += 1;
                gcsfx_playWithPitch(0x66C, ml_map_f(health, 1.0f, 10.0f, 0.8f, 1.5f), 16000);
                activePlayer_setCurrentHealth(health);
                if (health == actor->unk6C_0) {
                    func_80090708(0);
                    actor_mark_delete(actor);
                }
            }
            break;
    }
}

s32 chhoney_updateFade(Actor *actor) {
    if (((Struct_chhoney_46C *)actor)->unk78_5 || actor->unk64_17) {
        return FALSE;
    }
    if (map_hasSectionFlag(2)) {
        return FALSE;
    }
    if (timer_reachedZero(&actor->actorDataf[4]) && actor->unk64_16) {
        _subaddiefade_startFadeOut(actor);
        return TRUE;
    }
    return FALSE;
}

ActorData* chhoney_actor229_getActorData()
{
    return &D_80801048_chhoney;
}

ActorData* chhoney_actor196_getActorData()
{
    return &D_80801090_chhoney;
}

ActorData* chhoney_actor197_getActorData()
{
    return &D_808010D8_chhoney;
}
