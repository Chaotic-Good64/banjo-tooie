#include "common.h"
#include "gameflags.h"
#include "props.h"

typedef struct {
    u8 pad[0x64];
    u32 hi : 11;
    u32 b : 1;
    u32 lo : 20;
} BF_w64_20;

typedef struct {
    u8 pad0[0x65];
    u8 unk65;
    u8 pad66[0xC];
    u16 unk72;
} Struct_ch_eatopage_arg0;

typedef struct {
    u8 pad0[0x1A];
    u16 unk1A_5 : 11;
    u16 pad1A : 5;
} Struct_chcheatopage_194;

typedef struct {
    u8 pad[0x7C];
    u32 hi : 19;
    u32 b : 1;
    u32 lo : 12;
} BF_w7C_12;

void func_80103110(Actor*, u32);
s32 actor_setCollision(Actor*, s32);
void soundEffect_play(s32);
f32 time_getDelta(void);
s32 timer_reachedZero(f32 *);
u32 character_getActiveIndex(void);
void character_setControlState(s32, s32);
void actor_mark_delete(Actor *);
void _glcutDll_startCutscene(s32, s32);
void collectable_collectItem(s32, s32);
s32 actor_hasLineOfSightToPlayer(Actor *, s32);
void _fxsparkle_spawnAtPosition(f32 *, u32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);

void chcheatopage_collect(Actor *this, Struct_chcheatopage_194 *arg1);
s32 chcheatopage_isSpecialPage(Actor *this);

void chcheatopage_update(Actor *actor);
void func_80105834(Actor *);
void chcheatopage_draw(Struct_ch_eatopage_arg0 *arg0);
void *func_80108ED0();
void chcheatopage_init(Struct_ch_eatopage_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chcheatopage_eventHandler(Actor *this, s32 arg1, s32 arg2);

ActorData D_80800330_chcheatopage = {
    /*0x0*/ 0x187,
    /*0x2*/ PROP_136_CHEATOPAGE_REAL,
    /*0x4*/ 0x7F3,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcheatopage_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chcheatopage_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.8f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chcheatopage_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8410,
    /*0x3E*/ 0x2010,
    /*0x40*/ chcheatopage_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u8 D_80800378_chcheatopage[8] = { 24, 0, 0, 0, 0, 0, 0, 0 };

ActorData* chcheatopage_getActorData()
{
    return &D_80800330_chcheatopage;
}

void chcheatopage_init(Struct_ch_eatopage_arg0 *arg0) {
    func_80103110(arg0, 0);
    actor_setCollision(arg0, flag_getValue(FLAG2_666_UNK) == 0);
    if (((BF_w64_20 *)(arg0))->b) {
        soundEffect_play(0x77);
        arg0->unk65 = (u8) (arg0->unk65 & 0xFFEF);
    }
}

void chcheatopage_update(Actor *actor) {
    s32 state = actor->unk70_10;
    switch (state) {
        case 1:
            *(f32 *)((u8 *)actor + 0x48) += 186.0f * time_getDelta();
            func_80103110(actor, 0);
            break;
        case 2:
            if (timer_reachedZero(&actor->unk58)) {
                character_setControlState(character_getActiveIndex(), 0);
                actor_mark_delete(actor);
                _glcutDll_startCutscene(0xAD, 1);
            }
            break;
        default:
            break;
    }
}

s32 chcheatopage_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3E:
            chcheatopage_collect(this, *(ActorMarker **)&arg2);
            return 1;
        case 0x13:
            *(s32 *)&this->unk50 = *(s32 *)&arg2;
            break;
        case 0x14:
            this->unk64_20 = TRUE;
            break;
        default:
            return 0;
    }
    return 1;
}

void chcheatopage_collect(Actor *this, Struct_chcheatopage_194 *arg1) {
    if (actor_hasLineOfSightToPlayer(this, arg1->unk1A_5)) {
        _fxsparkle_spawnAtPosition(this->position, 0x14);
        inventory_incrementValue(0x4A);
        collectable_collectItem(*(s32 *)((u8 *)this + 0x50), 4);
        soundEffect_play(0x72);
        if (collectable_getCollected(4) == 5) {
            _subaddiedialog_show(this->marker, 0x114A, 4, NULL, 0);
        }
        if (!chcheatopage_isSpecialPage(this) && !flag_getAndSetValue(FLAG_067_FTT_ITEM_CHEATO_PAGE, 1)) {
            character_setControlState(character_getActiveIndex(), 2);
            actor_disableCollision(this);
            func_80101FDC(this, 2);
            *(f32 *)((u8 *)this + 0x58) = 0.75f;
            func_80103110(this, 1);
            this->unk64_16 = FALSE;
            this->unk74_20 = FALSE;
        } else {
            actor_mark_delete(this);
        }
    }
}

void chcheatopage_draw(Struct_ch_eatopage_arg0 *arg0) {
    func_80101870();
    if ((((BF_w7C_12 *)(arg0))->b) && (((u32) arg0->unk72 >> 0xA) == 1)) {
        func_80103110(arg0, 1);
    }
}

s32 chcheatopage_isSpecialPage(Actor *this) {
    s32 i;

    for (i = 0; i < 1; i++) {
        if (D_80800378_chcheatopage[i] == *(s32 *)&this->unk50) {
            return 1;
        }
    }
    return 0;
}
