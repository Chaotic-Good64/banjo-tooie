#include "common.h"

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    f32 unk2C;
    u8 pad30[0x3E];
    u16 unk6E;
} Struct_ch_squits_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
} Struct_chsquits_sound;

typedef struct {
    Struct_chsquits_sound *unk0;
    s32 unk4;
    f32 unk8;
} Struct_chsquits_80800694;

s32 player_isCachedWithinRange(f32 *, s32);
s32 timer_reachedZero_dupe(f32 *);
s32 _subaddiedialog_show(ActorMarker *, s32, s32, f32 *, s32);
void func_80101FDC(Actor *, s32);
void chsquits_updateStateTimer(Actor *);
typedef struct Struct_chsquits_1A4 Struct_chsquits_1A4;
s16 chsquits_chooseUnusedText(Struct_chsquits_1A4 *);
void chsquits_update(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chsquits_init(Struct_ch_squits_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chsquits_eventHandler(Actor *this, s32 arg1, s32 arg2);

s32 D_808005B0_chsquits[12] = {
    0x042B55F0, 0x3F4CCCCD, 0x3E99999A, 0x042B55F0, 0x3F19999A, 0x3F4CCCCD, 0x055755F0, 0x3F99999A,
    0x40400000, 0x04E455F0, 0x3FA66666, 0x40866666,
};

s32 D_808005E0_chsquits[6] = { 0x042B55F0, 0x3F266666, 0x3E99999A, 0x04E455F0, 0x3FA66666, 0x3F800000 };

s32 D_808005F8_chsquits[9] = {
    0x055955F0, 0x3FB33333, 0x00000000, 0x042B55F0, 0x3F333333, 0x3F19999A, 0x042B55F0, 0x3ECCCCCD,
    0x40733333,
};

s32 D_8080061C_chsquits[30] = {
    0x042B55F0, 0x3FCCCCCD, 0x3E4CCCCD, 0x042B55F0, 0x3FB33333, 0x3ECCCCCD, 0x042B55F0, 0x3F99999A,
    0x3F19999A, 0x042B55F0, 0x3FCCCCCD, 0x3F4CCCCD, 0x042B55F0, 0x3FD9999A, 0x3F800000, 0x042B55F0,
    0x3FE66666, 0x3F99999A, 0x042B55F0, 0x3F99999A, 0x3FB33333, 0x042B7D00, 0x3EB33333, 0x3FCCCCCD,
    0x040955F0, 0x3F59999A, 0x4019999A, 0x04E455F0, 0x3FA66666, 0x404CCCCD,
};

Struct_chsquits_80800694 D_80800694_chsquits[4] = {
    { D_808005B0_chsquits, 4, 8.0f },
    { D_808005E0_chsquits, 2, 6.0f },
    { D_808005F8_chsquits, 3, 6.0f },
    { D_8080061C_chsquits, 10, 8.0f },
};

s16 D_808006C4_chsquits[2] = { 0x136A, 0x136B };
s16 D_808006C8_chsquits[8] = { 0x136C, 0x136D, 0x136E, 0x136F, 0x1377, 0x1378, 0x1379, 0x137A };

ActorData D_808006D8_chsquits = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4E9,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chsquits_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chsquits_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chsquits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800720_chsquits[4] = { 0x0021001E, 0x001D0001, 0x01F405DC, 0x00000000 };

ActorData* chsquits_getActorData()
{
    return &D_808006D8_chsquits;
}

f32 rand_fBounded(f32, f32);

void chsquits_init(Struct_ch_squits_arg0 *arg0) {
    arg0->unk6E = (u16) ((arg0->unk6E & 0xFE00) | 1);
    arg0->unk2C = rand_fBounded(5.0f, 8.0f);
}

void chsquits_update(Actor *this) {
    s32 textId;
    s32 shown;

    if (this->unk70_10 == 1 && timer_reachedZero_dupe(&this->unk58) && player_isCachedWithinRange(this->position, 0x190)) {
        textId = chsquits_chooseUnusedText((Struct_chsquits_1A4 *)this);
        shown = _subaddiedialog_show(this->marker, textId, 0, this->position, 0x8F);
        if (shown) {
            func_80101FDC(this, 2);
        }
        this->unk58 = rand_fBounded(5.0f, 8.0f);
    }
    chsquits_updateStateTimer(this);
}

int rand_percentChance(f32);
void mapModel_setAppendageVisibility(s32, s32);

s32 chsquits_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x2E:
            func_80101FDC(this, 1);
            break;
        case 0x95:
            if (!rand_percentChance(0.2f)) {
                mapModel_setAppendageVisibility(1, 0);
                actor_mark_delete(this);
            } else {
                mapModel_setAppendageVisibility(1, 1);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

s32 rand_iBounded(s32, s32);

struct Struct_chsquits_1A4 {
    u8 pad0[0x30];
    s32 unk30;
};

s16 chsquits_chooseUnusedText(Struct_chsquits_1A4 *arg0) {
    s32 count = 0;
    u32 i;
    s32 index;
    s32 found;

    for (i = 0; i < 10; i++) {
        if (!(arg0->unk30 & (1 << i))) {
            count++;
        }
    }
    if (count == 0) {
        arg0->unk30 = 0;
        count = 10;
    }
    index = rand_iBounded(0, count);
    found = 0;
    for (i = 0; i < 10; i++) {
        if (!(arg0->unk30 & (1 << i))) {
            if (found == index) {
                arg0->unk30 |= 1 << i;
                return D_808006C4_chsquits[i];
            }
            found++;
        }
    }
    return D_808006C4_chsquits[0];
}

s32 timer_reachedZero_dupe(f32 *);
void chsquits_resetQuestionState(Struct_ch_squits_arg0 *);
void chsquits_playTimedSounds(Actor *);
typedef struct {
    u8 pad0[0x6C];
    union {
        u32 flags;
        struct { u16 unk6C; u16 unk6E; } halves;
    } state;
} Struct_chsquits_state;

void chsquits_updateStateTimer(Actor *arg0) {
    Struct_chsquits_state *state = (Struct_chsquits_state *)arg0;
    s32 temp_t6 = state->state.flags & 0x1FF;

    if (temp_t6 != 0) {
        if (temp_t6 == 1 && timer_reachedZero_dupe(&arg0->actorDataf[5])) {
            state->state.halves.unk6E &= 0xFE00;
            chsquits_resetQuestionState((Struct_ch_squits_arg0 *)arg0);
        }
    } else {
        chsquits_playTimedSounds(arg0);
    }
}

s32 timer_reachedValueInc(f32*, f32);
void sfxsource_setSoundId(s32);
void sfxsource_setSoundListVolume(s32);
void sfxsource_setSoundListPitch(f32);

void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 chsquits_isTimeCrossed(f32, f32, f32);

void chsquits_playTimedSounds(Actor *arg0) {
    Struct_chsquits_80800694 *temp_s5 = &D_80800694_chsquits[arg0->actorData[4]];
    f32 temp_f24 = arg0->actorDataf[5];
    s32 sp54 = timer_reachedValueInc(&arg0->actorDataf[5], temp_s5->unk8);
    s32 i;
    Struct_chsquits_sound *temp_s0;

    for (i = 0; i < temp_s5->unk4; i++) {
        temp_s0 = &temp_s5->unk0[i];
        if (chsquits_isTimeCrossed(arg0->actorDataf[5], temp_f24, temp_s0->unk8)) {
            sfxsource_setSoundId(temp_s0->unk0);
            sfxsource_setSoundListVolume(temp_s0->unk2);
            sfxsource_setSoundListPitch(rand_fBounded(-0.05f, 0.05f) + temp_s0->unk4);
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80800720_chsquits);
        }
    }
    if (sp54) {
        arg0->unk6C_0 = 1;
        arg0->actorDataf[5] = rand_fBounded(5.0f, 8.0f);
    }
}

s32 chsquits_isTimeCrossed(f32 arg0, f32 arg1, f32 arg2) {
    if ((arg2 < arg0) && (arg1 <= arg2)) {
        return 1;
    }
    return 0;
}

void chsquits_resetQuestionState(Struct_ch_squits_arg0 *arg0) {
    arg0->unk28 = rand_iBounded(0, 4);
    arg0->unk2C = 0.0f;
}
