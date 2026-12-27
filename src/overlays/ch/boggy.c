#include "common.h"
#include "gameflags.h"
#include "props.h"

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
} Struct_ch_boggy_arg0;

typedef struct {
    u8 pad0[0x18];
    f32 unk18[3];
    u8 pad24[0x58];
    u32 unk7C_31 : 19;
    u32 unk7C_12 : 1;
    u32 unk7C_11 : 12;
} Struct_chboggy_504;

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
    u8 pad3C[8];
    f32 unk44;
    u8 pad48[4];
    f32 unk4C;
    u8 pad50[0x26];
    u16 unk76_15 : 9;
    u16 unk76_6 : 7;
} Struct_chboggy_80800634;

s32 _subaddieaudioquick_playAtAnimTimes(Actor *, f32 *, u32 *, f32 *);
void _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
s32 flag_getValue(s32);
s32 func_800902E4(f32*, f32, s32, Actor**);
u32 character_getActiveIndex(void);
s32 character_getInventByProp(s32 arg0, PropId prop);
PropId activePlayer_getHeldProp();
s32 activePlayer_tryThrowHeldProp();
void func_80090768(void*);
void inventory_showValue(s32);
void character_setControlStateWithPosition(s32, s32, f32 *);
void flag_setValueTrue(s32);
s32 _subaddiedialog_tryStartDialogSet(Actor *, f32 *, s32 *, s32 *, s32);
s32 actor_isAnimAt(Actor *, f32);
s32 collectable_isCollected(s32, s32);
s32 collectable_isSpawned(s32, s32);
void func_80108B04(Actor *, u32);
void func_80101FDC(Actor *, u32);
s32 _subaddiedialog_findDialogOption(Actor *, s32, s32, s32);
void modelRender_clearAppendageVisibility();
void modelRender_setAppendageVisibility(s32, s32);
void actor_preDraw(Actor *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
ActorMarker *collectable_spawnUncollectedItem(s32, s32, f32 *, s32, s32);
f32 *_chbounce_getVelocity(Actor *);
void *_idworld_getGlowData(s32);
f32 _idglowa_getAmount(void *);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
void sfxsource_setMapLifetime(u8, s32);
void sfxsource_setEnvelope(u8, f32, f32, f32);
void sfxsource_play(u8);

void chboggy_handleDialogResult(Actor *actor, s32 dialog, s32 arg2);
void chboggy_updateGlowMusic(Actor *this);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chboggy_Anim;

void chboggy_update(Actor *actor);
void func_80105834(Actor *);
void chboggy_actor4A5_draw(Struct_chboggy_504 *this, s32 arg1);
void chboggy_init(Struct_ch_boggy_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chboggy_eventHandler(Actor *this, s32 event, s32 arg2);
void func_80102EC0(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chboggy_actor530_init(Struct_chboggy_80800634 *this);

u32 D_808006A0_chboggy[4] = { 0x0013049E, 0x000A00CC, 0x00163A98, 0x00000000 };
u32 D_808006B0_chboggy[2] = { 0x001304A4, 0x00180000 };
u32 D_808006B8_chboggy[4] = { 0x00130402, 0x000D00CC, 0x00E60016, 0x3A980000 };
u32 D_808006C8_chboggy[4] = { 0x00130402, 0x000D00CC, 0x00E60016, 0x23280000 };
u32 D_808006D8_chboggy[4] = { 0x0013049F, 0x000D00CC, 0x00E60016, 0x3A980000 };
u32 D_808006E8_chboggy[4] = { 0x00130430, 0x000A00E6, 0x00162710, 0x00000000 };
u32 D_808006F8_chboggy[3] = { 0x00130613, 0x00163A98, 0x00000000 };
u32 D_80800704_chboggy[3] = { 0x001305BB, 0x00163A98, 0x00000000 };
u32 D_80800710_chboggy[4] = { 0x00130663, 0x000A00CC, 0x00162328, 0x00000000 };
f32 D_80800720_chboggy[4] = { 0.1983f, 0.2583f, 0.3183f, -1.0f };
f32 D_80800730_chboggy[4] = { 0.1883f, 0.2283f, 0.2683f, -1.0f };
f32 D_80800740_chboggy[3] = { 0.24f, 0.35f, -1.0f };
f32 D_8080074C_chboggy[5] = { 0.7199f, 0.7899f, 0.8499f, 0.8899f, -1.0f };
f32 D_80800760_chboggy[4] = { 0.35f, 0.47f, 0.53f, -1.0f };

Struct_chboggy_Anim D_80800770_chboggy[4] = {
    { 0.0f, 0, 0 },
    { 9.0f, 0x441, 1 },
    { 9.0f, 0x442, 2 },
    { 5.4f, 0x443, 1 },
};

s32 D_80800790_chboggy[14] = {
    0x00000001, 0x12BF0100, 0x00000001, 0x12C00200, 0x00000200, 0x12DC0100, 0x00000200, 0x12C00200,
    0x00000400, 0x12DD0100, 0x00000400, 0x12DE0200, 0xFFFEDFFF, 0x120B0300,
};

s32 D_808007C8_chboggy[14] = {
    0x00000001, 0x12C10100, 0x00000001, 0x12C20200, 0x00000200, 0x12C10100, 0x00000200, 0x12C20200,
    0x00000400, 0x12C10100, 0x00000400, 0x12C20200, 0xFFFEDFFF, 0x120B0300,
};

u32 D_80800800_chboggy[4] = { 0x04370000, 0x01900047, 0x0000000C, 0x03640000 };
u32 D_80800810_chboggy[4] = { 0x04390000, 0x01900047, 0x0000000C, 0x03640000 };
s32 D_80800820_chboggy[4] = { 0x00130430, 0x000A0133, 0x00167FBC, 0x00000000 };
s16 D_80800830_chboggy[8] = { 0x0306, 0x0013, 0x0666, 0x0017, 0x1F40, 0x2328, 0x000F, 0x0000 };

ActorData D_80800840_chboggy = {
    /*0x0*/ 0x379,
    /*0x2*/ 0x4A5,
    /*0x4*/ 0x8F1,
    /*0x6*/ 1,
    /*0x8*/ D_80800770_chboggy,
    /*0xC*/ chboggy_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chboggy_actor4A5_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x50A,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x14,
    /*0x32*/ 0,
    /*0x34*/ chboggy_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x3406,
    /*0x40*/ chboggy_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800888_chboggy = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x530,
    /*0x4*/ 0x5EE,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chboggy_actor530_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C02,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chboggy_init(Struct_ch_boggy_arg0 *arg0) {
    arg0->unk38 = 0.18f;
    if ((flag_getValue(FLAG_439_UNK) != 0) || (_glcutDll_isSpecialCutsceneActive() != 0)) {
        func_80101FDC(arg0, 3);
    }
}

void chboggy_handleDialogResult(Actor *actor, s32 dialog, s32 arg2) {
    s32 first = _subaddiedialog_findDialogOption(actor, dialog, (s32)D_80800790_chboggy, 7);
    s32 second = _subaddiedialog_findDialogOption(actor, dialog, (s32)D_808007C8_chboggy, 7);
    if (first == 1) {
        func_80101FDC(actor, 1);
        flag_setValueTrue(FLAG_447_UNK);
    } else if (second == 1) {
        character_setControlState(character_getActiveIndex(), 0);
    }
}

s32 chboggy_eventHandler(Actor *this, s32 event, s32 arg2) {
    switch (event) {
        case 0x2E:
            chboggy_handleDialogResult(this, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            return 1;
        case 0x1F:
            modelRender_clearAppendageVisibility();
            actor_preDraw(this);
            modelRender_setAppendageVisibility(3, (this->unk70_10 == 1) ? 1 : 2);
            return 1;
        case 0x7D:
            func_80101FDC(this, 2);
            return 1;
        case 0x3D:
            if (arg2 == 0x22B) {
                _subaddieaudioquick_playSound(this, &this->actorDataf[4], D_80800820_chboggy);
                this->actorDataf[1] -= 60.0f;
                _chbounce_getVelocity(actorList_getFromMarker(collectable_spawnUncollectedItem(0x40, 1, this->actorDataf, 0, 0)))[1] = 0.0f;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chboggy_update(Actor *actor) {
    _sudeflect_updateSphereCollisions(actor->position, 175.0f, 175.0f, 14);
    chboggy_updateGlowMusic(actor);
    switch (actor->unk70_10) {
        case 1:
            _subaddieaudioquick_playAtAnimTime(actor, &actor->actorDataf[4], D_808006A0_chboggy, 0.1298f);
            _subaddieaudioquick_playAtAnimTimes(actor, &actor->actorDataf[4], D_80800704_chboggy, D_80800740_chboggy);
            _subaddieaudioquick_playAtAnimTime(actor, &actor->actorDataf[4], D_80800710_chboggy, 0.42f);
            _subaddieaudioquick_playAtAnimTime(actor, &actor->actorDataf[4], D_808006F8_chboggy, 0.58f);
            _subaddieaudioquick_playAtAnimTimes(actor, &actor->actorDataf[4], D_808006C8_chboggy, D_8080074C_chboggy);
            if (flag_getValue(FLAG_447_UNK)) {
                func_800902E4(actor->position, 400.0f, 0x4D7, &actor);
                if (character_getInventByProp(character_getActiveIndex(), 0x4D7) || activePlayer_getHeldProp() == 0x4D7) {
                    if (activePlayer_tryThrowHeldProp()) {
                        func_80090768(actor->actorDataf);
                        inventory_showValue(0x51);
                        character_setControlStateWithPosition(character_getActiveIndex(), 2, actor->position);
                    }
                }
            }
            if (flag_getValue(FLAG_439_UNK)) {
                flag_setValueTrue(FLAG_437_HFP_BOGGY);
            }
            _subaddiedialog_tryStartDialogSet(actor, actor->position, D_80800800_chboggy, D_80800790_chboggy, 7);
            break;
        case 2:
            _subaddieaudioquick_playAtAnimTime(actor, &actor->actorDataf[4], D_808006B0_chboggy, 0.05f);
            _subaddieaudioquick_playAtAnimTimes(actor, &actor->actorDataf[4], D_808006E8_chboggy, D_80800760_chboggy);
            _subaddieaudioquick_playAtAnimTimes(actor, &actor->actorDataf[4], D_808006B8_chboggy, D_80800730_chboggy);
            if (actor_isAnimAt(actor, 0.6f) && !collectable_isCollected(0x40, 1) && !collectable_isSpawned(0x40, 1)) {
                func_80108B04(actor, 0x22B);
            }
            if (actor_isAnimAt(actor, 0.99f)) {
                func_80101FDC(actor, 3);
            }
            break;
        case 3:
            _subaddieaudioquick_playAtAnimTime(actor, &actor->actorDataf[4], D_808006D8_chboggy, 0.22f);
            _subaddieaudioquick_playAtAnimTimes(actor, &actor->actorDataf[4], D_808006B8_chboggy, D_80800720_chboggy);
            _subaddiedialog_tryStartDialogSet(actor, actor->position, D_80800810_chboggy, D_808007C8_chboggy, 7);
            break;
    }
}

void chboggy_actor4A5_draw(Struct_chboggy_504 *this, s32 arg1) {
    actor_drawWithOnscreenEvent((Actor *)this, arg1);
    if (this->unk7C_12) {
        refPoints_getPosition(refPoints_getBuffer(), 4, this->unk18);
    }
}

void chboggy_updateGlowMusic(Actor *this) {
    s32 frame;
    void *glow;
    u8 sp1F;

    glow = _idworld_getGlowData(0x35C);
    if (glow != NULL) {
        frame = _idglowa_getAmount(glow) * 32.0f;
        if (frame == 0x13) {
            flag_setValueTrue(FLAG3_A2E_UNK);
        }
        if (frame == 0x12 && flag_getValue(FLAG3_A2E_UNK)) {
            sp1F = sfxsource_playSoundList(0, NULL, D_80800830_chboggy);
            sfxsource_setMapLifetime(sp1F, 1);
            sfxsource_setEnvelope(sp1F, 1.0f, 1.4f, 1.0f);
            sfxsource_play(sp1F);
            flag_setValueFalse(FLAG3_A2E_UNK);
        }
    }
}

ActorData* chboggy_actor4A5_getActorData()
{
    return &D_80800840_chboggy;
}

void chboggy_actor530_init(Struct_chboggy_80800634 *this) {
    this->unk44 = this->unk76_15;
    this->unk4C = this->unk38 * 100.0f;
    this->unk38 = 2.0f;
}

ActorData* chboggy_actor530_getActorData()
{
    return &D_80800888_chboggy;
}
