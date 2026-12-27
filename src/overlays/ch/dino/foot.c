#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    u8 pad8[0x4];
    f32 unkC;
    u8 pad10[0x8];
    f32 unk18;
    u8 pad1C[0x4];
    f32 unk20;
    u8 pad24[0x14];
    f32 unk38;
    u8 pad3C[0xC];
    f32 unk48;
    u8 pad4C[0xC];
    f32 unk58;
} Struct_dino_foot_arg0;

typedef struct {
    u8 pad0[0x64];
    u32 pad64_21 : 11;
    u32 unk64_20 : 1;
    u32 pad64_0 : 20;
} Struct_chdinofoot_5C4;

f32 func_800F3780(f32, f32 *, s32);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimAt(Actor *, f32);
void player_predictPosition(s32, f32 *, f32);
s32 timer_reachedZero(f32 *);
s32 timer_reachedZero_dupe(f32 *);
void _chbadshad_updateShadow(Actor *, f32 *, f32);
void _subaddiefade_setAlpha(Actor *, s32);
s32 player_canCachedPlayerReadInput();
void player_getCachedCoords(f32 *);
void character_getCoords(s32, f32 *);
void _capod_entrypoint_13(ActorMarker *, void *, s32, s32);
u32 character_getActiveIndex(void);
s32 func_800F6438(u32);
void _chintrotext_queueText(s32, s32, s32, s32);
s32 actor_enableCollision(Actor *);
s32 actor_disableCollision(Actor *);
s32 actor_isAnimStopped(Actor *);
void func_800FDC28();
s32 character_canReadInput(s32);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
s32 _glcutDll_isSpecialCutsceneActive();
void func_80102424(Actor*, s32);
void _subaddiefade_setGrayscaleColor(Actor*, s32, s32, s32);
void actor_setScale(Actor*, f32);
f32 ml_normalizeAngle_f(f32);
f32 func_8010CD28(Actor *);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
f32 ml_vec3f_distance_sq(f32 a[3], f32 b[3]);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_set_length(f32 vec[3], f32 target_length);
f32 time_getDelta(void);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
void _subaddieaudioquick_playSound(Actor *, f32[3], s32 *);
s32 particleEmitter_spawnFromCommands(f32[3], f32[3], f32, s32, s32 *);
s32 camShake_play(s32, f32, f32);
void rumble_playEven(s32, f32, f32);

void chdinofoot_handleCollisionEvent(Actor *this, ActorMarker *other);
s32 chdinofoot_isPlayerInRange(Actor *actor);
s32 chdinofoot_startCutscene(Actor *this);
s32 chdinofoot_updateFootTarget(Struct_dino_foot_arg0 *arg0);
void chdinofoot_updatePosition(Actor *this);
s32 chdinofoot_playStepImpact(Actor *this);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chdinofoot_Anim;

void chdinofoot_update(Actor *this);
void func_80105834(Actor *);
void chdinofoot_draw(s32 arg0, s32 arg1);
void *func_80108ED0();
void chdinofoot_init(Struct_dino_foot_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chdinofoot_eventHandler(Actor *this, s32 arg1, s32 arg2);

Struct_chdinofoot_Anim D_808007E0_chdinofoot[7] = {
    { 0.0f, 0, 0 },
    { 1.183f, 0x16A, 68 },
    { 1.183f, 0x16A, 68 },
    { 1.183f, 0x16A, 68 },
    { 1.183f, 0x16A, 2 },
    { 1.183f, 0x16A, 68 },
    { 1.183f, 0x16A, 2 },
};

ActorData D_80800818_chdinofoot = {
    /*0x0*/ 0x2F5,
    /*0x2*/ 0x362,
    /*0x4*/ 0x6D3,
    /*0x6*/ 1,
    /*0x8*/ D_808007E0_chdinofoot,
    /*0xC*/ chdinofoot_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chdinofoot_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x420,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdinofoot_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8080,
    /*0x3E*/ 0x490,
    /*0x40*/ chdinofoot_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80800860_chdinofoot[8] = { 0.0f, 0.0f, 0.2f, 1.0f, 0.9f, 1.0f, 1.0f, 0.0f };
u32 D_80800880_chdinofoot[4] = { 0x0013054E, 0x0018000D, 0x00C000D9, 0x00020000 };
s32 D_80800890_chdinofoot[4] = { 0x0013056E, 0x0018000D, 0x009900CC, 0x00020000 };

s32 D_808008A0_chdinofoot[17] = {
    0x001D09DD, 0x002B0200, 0x02800022, 0x03000400, 0x06000800, 0x00150019, 0x00990019, 0x00000007,
    0x0027FF9C, 0xFF9C0064, 0x0064002D, 0x00C8012C, 0x001FC896, 0x6400000B, 0x00C80190, 0x00640032,
    0x00000000,
};

ActorData* chdinofoot_getActorData()
{
    return &D_80800818_chdinofoot;
}

void chdinofoot_init(Struct_dino_foot_arg0 *arg0) {
    if (_glcutDll_isSpecialCutsceneActive() != 0) {
        func_80102424(arg0, 5);
        arg0->unk58 = 1.4f;
    }
    _subaddiefade_setGrayscaleColor(arg0, 0x60, 0x80, 0x60);
    actor_setScale(arg0, arg0->unk38 * 4.0f);
}

void chdinofoot_update(Actor *this) {
    if (func_800F6438(character_getActiveIndex())) {
        player_predictPosition(character_getActiveIndex(), this->actorDataf, 0.79998779296875f);
        this->actorDataf[1] = this->position[1];
    }
    switch (this->unk70_10) {
        case 1:
            if (!chdinofoot_startCutscene(this) && !this->unk64_20 && timer_reachedZero_dupe(&this->unk58)) {
                func_80102424(this, 3);
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&this->unk58)) {
                _chintrotext_queueText(0x18B9, 7, 1, 0);
                func_80102424(this, 4);
                actor_enableCollision(this);
            }
            break;
        case 3:
            if (this->unk64_20 || chdinofoot_updateFootTarget(this)) {
                func_80102424(this, 4);
                actor_enableCollision(this);
            }
            break;
        case 4:
            chdinofoot_playStepImpact(this);
            if (actor_isAnimAt(this, 0.6f)) {
                actor_disableCollision(this);
            }
            if (actor_isAnimStopped(this)) {
                func_80102424(this, 1);
                this->unk58 = 1.399993896484375f;
            }
            break;
        case 5:
            if (timer_reachedZero(&this->unk58)) {
                func_80102424(this, 6);
            }
            break;
        case 6:
            chdinofoot_playStepImpact(this);
            if (actor_isAnimStopped(this)) {
                func_80102424(this, 5);
                this->unk58 = 1.4f;
            }
            break;
    }
    _subaddiefade_setAlpha(this, func_800F3780(actor_getAnimTimer(this), D_80800860_chdinofoot, 4) * 255.0f);
    _chbadshad_updateShadow(this, this->position, 8.5f);
}

s32 chdinofoot_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3F:
            chdinofoot_handleCollisionEvent(this, *(ActorMarker **)&arg2);
            break;
        case 0xB:
            this->unk64_20 = FALSE;
            func_800FDC28(0);
            return 3;
        default:
            return 0;
    }
    return 1;
}

void chdinofoot_draw(s32 arg0, s32 arg1) {
    s32 sp1C;

    sp1C = _subaddiefade_getAlpha();
    _subaddiefade_setAlpha(arg0, 0xFF);
    func_80101870(arg0, arg1);
    _subaddiefade_setAlpha(arg0, sp1C);
}

void chdinofoot_handleCollisionEvent(Actor *this, ActorMarker *other) {
    if (other->unk24_22 == 0) {
        if (this->unk70_10 == 4 && actor_getAnimTimer(this) < 0.4f) {
            character_checkInterrupt(character_getActiveIndex(), 0x5A);
            actor_disableCollision(this);
            return;
        }
        character_tryActorDamageInterrupt(character_getActiveIndex(), 0xA, this->marker);
        actor_disableCollision(this);
    }
}

s32 chdinofoot_isPlayerInRange(Actor *actor) {
    f32 position[3];
    Actor **unused = &actor;

    if (!player_canCachedPlayerReadInput()) {
        return FALSE;
    }
    player_getCachedCoords(position);
    if (position[2] > 3500.0f || position[2] < -4000.0f) {
        return FALSE;
    }
    return TRUE;
}

s32 chdinofoot_startCutscene(Actor *this) {
    s32 player = character_getActiveIndex();
    f32 position[3];

    if (!func_800F6438(player) || !character_canReadInput(player)) {
        return 1;
    }
    if (!flag_getValue(FLAG_0C5_UNK)) {
        character_getCoords(player, position);
        if (position[2] < 4500.0f) {
            flag_setValueTrue(FLAG_0C5_UNK);
            this->unk64_20 = TRUE;
            func_80102424(this, 2);
            this->unk58 = 21.5f;
            _capod_entrypoint_13(this->marker, NULL, 1, 0x10);
            func_800FDC28(1);
        }
        return 1;
    }
    return 0;
}

s32 chdinofoot_updateFootTarget(Struct_dino_foot_arg0 *arg0) {
    if (chdinofoot_isPlayerInRange(arg0) != 0) {
        arg0->unk4 = (f32) arg0->unk18;
        arg0->unkC = (f32) arg0->unk20;
        arg0->unk48 = ml_normalizeAngle_f(func_8010CD28(arg0) + 180.0f);
        return 1;
    }
    return 0;
}

void chdinofoot_updatePosition(Actor *this) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];

    if (((Struct_chdinofoot_5C4 *)this)->unk64_20) {
        return;
    }
    if (_glcutDll_isSpecialCutsceneActive()) {
        return;
    }
    character_getCoords(character_getActiveIndex(), sp38);
    sp38[1] = -200.0f;
    ml_vec3f_interpolate(sp2C, (f32 *)((u8 *)this + 0x18), sp38, 0.5f);
    if (10000.0f < ml_vec3f_distance_sq(this->position, sp2C)) {
        ml_getdiff_vec3f(sp44, sp2C, this->position);
        ml_vec3f_set_length(sp44, time_getDelta() * 500.0f);
        this->position[0] += sp44[0];
        this->position[2] += sp44[2];
    }
}

s32 chdinofoot_playStepImpact(Actor *this) {
    _subaddieaudioquick_playAtAnimTime(this, this->position, D_80800880_chdinofoot, 0.0f);
    if (actor_getAnimTimer(this) < 0.4f) {
        chdinofoot_updatePosition(this);
    }
    if (actor_isAnimAt(this, 0.4f)) {
        _subaddieaudioquick_playSound(this, this->position, D_80800890_chdinofoot);
        particleEmitter_spawnFromCommands(this->position, this->position, 1.0f, 6, D_808008A0_chdinofoot);
        camShake_play(0, 40.0f, 0.8f);
        rumble_playEven(0, 3.0f, 0.25f);
        return 1;
    }
    return 0;
}
