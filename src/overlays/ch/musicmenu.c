#include "common.h"
#include "gameflags.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    s8 unk3;
} Struct_chmusicmenu_song;

typedef struct {
    Struct_chmusicmenu_song *unk0;
    u8 unk4;
    u8 unk5;
} Struct_chmusicmenu_album;

typedef struct {
    s16 unk0[3];
} Struct_chmusicmenu_1554;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chmusicmenu_arg2;

void _gcnewoption_initActor(Actor *, u32, u32 (*)(), u32, s32);
void _gcnewoption_freeActor(Actor *, u32);
void _gcnewoption_setOptionCount(void *, u32);
void _gcnewoption_setTotalOptionCount(void *, u32);
void _gcnewoption_setMode(void *, u8);
void _gcnewoption_start(void *);
void _gcnewoption_setTitleScroll(void *, u32, u32, u32, f32);
u32 _gcnewoption_setNoTitle();
void _gcnewoption_setLayout(void *, s32, s32, s32, f32, f32);
s32 _capod_entrypoint_21(ActorMarker *, ActorMarker *, s32, s32);
s32 _capod_entrypoint_22(void);
s32 _gccubesearch_findNearestPosition3D(f32 *, s32, f32 *);
s32 _glcutDll_isSpecialCutsceneActive(void);
u32 character_getActiveIndex(void);
void activePlayer_resetDrone(void);
void func_8008F8D8(s32);
void activePlayer_setDroneCallback(void *, ActorMarker *);
void func_8008F938(s32);
void activePlayer_droneToPositionAtSpeed(f32 *, f32);
void character_setControlState(s32, s32);
void character_setControlStateWithPosition(s32, s32, f32 *);
void comusic_stopTrackWhenSilent(s32);
void comusic_fadeTrack(s32, s32, s32);
void comusic_requestThemeRefresh(void);
void func_800FECB8(u32);
void event_sendToAllActors(s32, s32);
void func_80102424(Actor *, s32);
void func_8010D5DC(void);
void actor_mark_delete(Actor *);
void flag_setValueFalse(s32);
s32 rand_iBounded(s32, s32);
void flag_setValueTrue(s32);
void _gcnewoption_setOptionTextId(void *, s32, s16);
void _gcnewoption_setTitleTextId(void *, u32);
void _gcnewoption_hideZoomBoxes(void *);
int rand_percentChance(f32);
s32 comusic_hasTrackBeenHeard(s32);
void _gcnewoption_setOptionText(void *, u32, s16);
void _gcnewoption_setOptionColor(void *, u32, void *);
void _gcnewoption_setOptionHighlight(void *, u32, s32);
void _gcnewoption_setSelection(void *, s32);
void soundEffect_play(s32);
u32 _gcnewoption_enterSelectionState(void * a0, u32 a1);
void* actor_getAdditionalMem(Actor*, u32);
s32 cheat_isActive(u32);
void actor_setDrawListMask(Actor *, u32);
s32 controller_getButtonFrames(u8, s32);
s32 comusic_isTrackQueued(s32);
void _gcnewoption_update(void *);
s32 _subaddiedialog_show(ActorMarker*, u32, u32, f32*, u32);
s32 actor_isWithinActiveRegion(Actor *);
s32 timer_reachedZero_dupe(f32 *);
s32 actor_getDrawListIndex();
void modelRender_setAppendageVisibility(s32, s32);

void chmusicmenu_updateCutscene(Actor *arg0);
s32 chmusicmenu_getSongTextId(s32 arg0);
void chmusicmenu_updateOptions(Actor *actor, void *arg1);
void chmusicmenu_updateSelection(Actor *arg0, s32 arg1);
void chmusicmenu_updateTrack(Actor *arg0);
void chmusicmenu_playTrack(Actor *arg0, s32 arg1, f32 arg2);
void chmusicmenu_selectTrack(Actor *this);
void chmusicmenu_stopTrack(Actor *arg0);
void chmusicmenu_updateMenuEvent(Actor *arg0, s32 arg1, s32 arg2, u32 arg3);
void chmusicmenu_setMenuState(Actor *arg0, s32 arg1);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chmusicmenu_Anim;

void chmusicmenu_actor1A5_update(Actor *arg0);
void func_80105834(Actor *);
void chmusicmenu_actor1A5_draw(Actor *arg0, s32 arg1);
void chmusicmenu_actor1A5_free(Actor *arg0);
void chmusicmenu_actor1A5_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chmusicmenu_actor1A5_eventHandler(Actor *this, s32 arg1, Struct_chmusicmenu_arg2 arg2);
void func_80101870(Actor *, GraphicsBuffers *);
s32 chmusicmenu_actor534_eventHandler(Actor *arg0, s32 arg1, u32 arg2);

s16 D_808012A0_chmusicmenu[48] = {
    50, 51, 85, 57, 56, 62, 66, 72,
    64, 73, 71, 76, 69, 75, 79, 80,
    83, 59, 82, 78, 63, 99, 65, 86,
    87, 97, 118, 117, 126, 130, 122, 88,
    89, 90, 91, 92, 93, 98, 127, 94,
    95, 31, 32, 101, 102, 100, 84, 154,
};

Struct_chmusicmenu_song D_80801300_chmusicmenu[5] = {
    { 50, 0, 1 },
    { 50, 255, 1 },
    { 50, 0, 2 },
    { 51, 0, -1 },
    { 85, 0, -1 },
};

Struct_chmusicmenu_song D_80801314_chmusicmenu[6] = {
    { 57, 0, 3 },
    { 57, 1, 3 },
    { 57, 0, 8 },
    { 57, 0, 5 },
    { 57, 0, 6 },
    { 56, 0, -1 },
};

Struct_chmusicmenu_song D_8080132C_chmusicmenu[7] = {
    { 62, 0, 11 },
    { 62, 1, 11 },
    { 62, 0, 12 },
    { 62, 0, 17 },
    { 62, 0, 13 },
    { 66, 0, -1 },
    { 72, 0, -1 },
};

Struct_chmusicmenu_song D_80801348_chmusicmenu[7] = {
    { 64, 0, 19 },
    { 64, 0, 20 },
    { 64, 0, 21 },
    { 64, 0, 22 },
    { 73, 0, -1 },
    { 71, 0, -1 },
    { 76, 0, -1 },
};

Struct_chmusicmenu_song D_80801364_chmusicmenu[11] = {
    { 69, 0, 29 },
    { 69, 1, 29 },
    { 69, 0, 31 },
    { 75, 1, 34 },
    { 75, 0, 32 },
    { 75, 1, 35 },
    { 75, 0, 37 },
    { 79, 0, -1 },
    { 80, 0, -1 },
    { 83, 0, -1 },
    { 59, 0, -1 },
};

Struct_chmusicmenu_song D_80801390_chmusicmenu[4] = {
    { 82, 0, 38 },
    { 82, 1, 38 },
    { 82, 0, 39 },
    { 78, 0, -1 },
};

Struct_chmusicmenu_song D_808013A0_chmusicmenu[4] = {
    { 63, 0, 41 },
    { 63, 0, 42 },
    { 63, 0, 43 },
    { 99, 0, -1 },
};

Struct_chmusicmenu_song D_808013B0_chmusicmenu[6] = {
    { 65, 0, 44 },
    { 65, 1, 44 },
    { 65, 0, 45 },
    { 65, 0, 47 },
    { 65, 0, 48 },
    { 86, 0, -1 },
};

Struct_chmusicmenu_song D_808013C8_chmusicmenu[8] = {
    { 87, 0, 50 },
    { 87, 1, 50 },
    { 87, 0, 51 },
    { 87, 0, 52 },
    { 87, 0, 53 },
    { 87, 0, 54 },
    { 118, 0, -1 },
    { 97, 0, -1 },
};

Struct_chmusicmenu_song D_808013E8_chmusicmenu[5] = {
    { 117, 0, 57 },
    { 117, 0, 58 },
    { 126, 0, -1 },
    { 130, 0, -1 },
    { 122, 0, -1 },
};

Struct_chmusicmenu_song D_808013FC_chmusicmenu[23] = {
    { 88, 0, 59 },
    { 88, 1, 59 },
    { 88, 0, 60 },
    { 88, 0, 61 },
    { 88, 0, 62 },
    { 88, 0, 63 },
    { 88, 0, 65 },
    { 88, 0, 67 },
    { 88, 0, 64 },
    { 88, 0, 66 },
    { 88, 0, 68 },
    { 89, 0, 55 },
    { 89, 0, 56 },
    { 90, 0, -1 },
    { 91, 0, -1 },
    { 92, 0, -1 },
    { 93, 0, -1 },
    { 98, 0, -1 },
    { 154, 0, -1 },
    { 127, 0, -1 },
    { 95, 0, -1 },
    { 94, 0, -1 },
    { 131, 0, -1 },
};

Struct_chmusicmenu_song D_80801458_chmusicmenu[9] = {
    { 125, 0, -1 },
    { 103, 0, -1 },
    { 36, 0, -1 },
    { 31, 0, -1 },
    { 32, 0, -1 },
    { 101, 0, -1 },
    { 102, 0, -1 },
    { 100, 0, -1 },
    { 84, 0, -1 },
};

Struct_chmusicmenu_Anim D_8080147C_chmusicmenu[15] = {
    { 0.0f, 0, 0 },
    { 3.5f, 0x1B6, 1 },
    { 3.2f, 0x2F, 1 },
    { 1.0f, 0x85, 1 },
    { 0.75f, 0x8F, 1 },
    { 1.0f, 0x157, 1 },
    { 1.35f, 0x15A, 1 },
    { 4.15f, 0x16C, 257 },
    { 2.0f, 0x16D, 1 },
    { 4.0f, 0x17B, 257 },
    { 4.7f, 0x189, 1 },
    { 5.0f, 0x1E7, 1 },
    { 3.25f, 0x2D3, 1 },
    { 1.5f, 0x2FA, 1 },
    { 5.5f, 0x32C, 1 },
};

Struct_chmusicmenu_album D_808014F4_chmusicmenu[12] = {
    { D_80801300_chmusicmenu, 5, 15 },
    { D_80801314_chmusicmenu, 6, 49 },
    { D_8080132C_chmusicmenu, 7, 63 },
    { D_80801348_chmusicmenu, 7, 80 },
    { D_80801364_chmusicmenu, 11, 110 },
    { D_80801390_chmusicmenu, 4, 166 },
    { D_808013A0_chmusicmenu, 4, 173 },
    { D_808013B0_chmusicmenu, 6, 168 },
    { D_808013C8_chmusicmenu, 8, 105 },
    { D_808013E8_chmusicmenu, 5, 34 },
    { D_808013FC_chmusicmenu, 23, 126 },
    { D_80801458_chmusicmenu, 9, 111 },
};

Struct_chmusicmenu_1554 D_80801554_chmusicmenu = { { 255, 255, 255 } };
Struct_chmusicmenu_1554 D_8080155C_chmusicmenu = { { 0, 0, 100 } };
f32 D_80801564_chmusicmenu[6] = { -500.0f, 0.0f, -2000.0f, -320.0f, 250.0f, -1650.0f };

ActorData D_8080157C_chmusicmenu = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1A5,
    /*0x4*/ 0x99C,
    /*0x6*/ 6,
    /*0x8*/ NULL,
    /*0xC*/ chmusicmenu_actor1A5_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chmusicmenu_actor1A5_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC01,
    /*0x28*/ chmusicmenu_actor1A5_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmusicmenu_actor1A5_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chmusicmenu_actor1A5_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808015C4_chmusicmenu = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x531,
    /*0x4*/ 0x9A3,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ NULL,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080160C_chmusicmenu = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x534,
    /*0x4*/ 0x6D6,
    /*0x6*/ 1,
    /*0x8*/ D_8080147C_chmusicmenu,
    /*0xC*/ NULL,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.2f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x100,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8200,
    /*0x3E*/ 0x2D02,
    /*0x40*/ chmusicmenu_actor534_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chmusicmenu_updateCutscene(Actor *arg0) {
    if (flag_getValue(FLAG_0C0_UNK) != 0) {
        if (arg0->actorData[4] != 0) {
            arg0->unk58 = 10.0f;
            _capod_entrypoint_22();
            _capod_entrypoint_21(arg0->marker, arg0->marker, 0x11, 4);
            arg0->actorData[4] = 0;
            event_sendToAllActors(0x6E, 0);
            return;
        }
        arg0->unk58 = 15.0f;
        _capod_entrypoint_22();
        _capod_entrypoint_21(arg0->marker, arg0->marker, 0x12, 4);
        arg0->actorData[4] = 1;
        event_sendToAllActors(0x6E, 1);
    }
}

s32 chmusicmenu_getSongTextId(s32 arg0) {
    if (arg0 < 9) {
        return arg0 + 0x1851;
    }
    return arg0 + 0x1860;
}

void chmusicmenu_updateOptions(Actor *actor, void *arg1) {
    s32 i;

    switch (actor->unk70_10) {
        case 1:
            _gcnewoption_setTitleTextId(arg1, 0x6F);
            for (i = 0; i < 12; i++) {
                if ((D_808014F4_chmusicmenu[i].unk5 == 0x50) && rand_percentChance(0.5f)) {
                    _gcnewoption_setOptionTextId(arg1, i, 0x51);
                } else {
                    _gcnewoption_setOptionTextId(arg1, i, D_808014F4_chmusicmenu[i].unk5);
                }
            }
            break;
        case 2:
            _gcnewoption_setTitleTextId(arg1, 0x6F);
            _gcnewoption_hideZoomBoxes(arg1);
            for (i = 0; i < D_808014F4_chmusicmenu[actor->actorData[6]].unk4; i++) {
                _gcnewoption_setOptionTextId(arg1, i, D_808014F4_chmusicmenu[actor->actorData[6]].unk5);
            }
            break;
    }
}

void chmusicmenu_updateSelection(Actor *arg0, s32 arg1) {
    s32 i;

    switch (arg0->unk70_10) {
        case 1:
            for (i = 0; i < 12; i++) {
                _gcnewoption_setOptionText(arg1, i, i + 0xA);
            }
            if (arg0->actorData[1] != -1) {
                _gcnewoption_setOptionHighlight(arg1, arg0->actorData[1], 1);
                _gcnewoption_setSelection(arg1, arg0->actorData[1]);
            }
            break;
        case 2: {
            Struct_chmusicmenu_1554 sp4C = D_80801554_chmusicmenu;
            Struct_chmusicmenu_1554 sp44 = D_8080155C_chmusicmenu;

            for (i = 0; i < D_808014F4_chmusicmenu[arg0->actorData[6]].unk4; i++) {
                _gcnewoption_setOptionText(arg1, i, i + 0xA);
                if (comusic_hasTrackBeenHeard((D_808014F4_chmusicmenu[arg0->actorData[6]].unk0)[i].unk0)) {
                    _gcnewoption_setOptionColor(arg1, i, &sp4C);
                } else {
                    _gcnewoption_setOptionColor(arg1, i, &sp44);
                }
            }
            if (arg0->actorData[1] == arg0->actorData[6] && arg0->actorData[0] != -1) {
                _gcnewoption_setOptionHighlight(arg1, arg0->actorData[0], 1);
                _gcnewoption_setSelection(arg1, arg0->actorData[0]);
            }
            break;
        }
    }
}

void chmusicmenu_updateTrack(Actor *arg0) {
    Struct_chmusicmenu_song *temp_v1;
    s32 sp38;
    s16 sp36;
    s32 sp30;

    if ((s32)arg0->actorData[0] >= 0 && (!arg0->unk74_30 || !arg0->unk74_29)) {
        temp_v1 = D_808014F4_chmusicmenu[arg0->actorData[6]].unk0;
        if (temp_v1[arg0->actorData[0]].unk3 != -1) {
            sp38 = -1;
            sp36 = -1;
            sp30 = temp_v1[arg0->actorData[0]].unk0;
            comusic_getTrackSettings(4, temp_v1[arg0->actorData[0]].unk3, temp_v1[arg0->actorData[0]].unk2, &sp38, &sp36);
            if (!arg0->unk74_30) {
                arg0->unk74_30 = comusic_setTrackChannelMask(sp30, sp38, arg0->actorData[3]);
            }
            if (!arg0->unk74_29) {
                arg0->unk74_29 = comusic_fadeTrackTempo(sp30, 60000000 / sp36, arg0->actorData[3]);
            }
        }
    }
}

void chmusicmenu_playTrack(Actor *arg0, s32 arg1, f32 arg2) {
    Struct_chmusicmenu_song *songs = D_808014F4_chmusicmenu[arg0->actorData[6]].unk0;

    if (arg2 == 0.0f) {
        soundEffect_play(songs[arg0->actorData[0]].unk0);
    } else {
        comusic_fadeTrack(songs[arg0->actorData[0]].unk0, -1, 0x14D);
    }
    arg0->unk74_30 = FALSE;
    arg0->unk74_29 = FALSE;
    arg0->actorDataf[3] = arg2;
    chmusicmenu_updateTrack(arg0);
}

void chmusicmenu_selectTrack(Actor *this) {
    s16 track;
    s32 pad;
    Struct_chmusicmenu_song *entry;

    if (!this->unk64_20) {
        comusic_addSoundCategory(5);
        this->unk64_20 = TRUE;
        flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    }
    entry = D_808014F4_chmusicmenu[this->actorData[6]].unk0;
    track = entry[this->actorData[0]].unk0;
    if (this->unk74_7 != 0) {
        comusic_fadeTrack((s32)this->unk74_7, 0, 0x14D);
        comusic_stopTrackWhenSilent((s32)this->unk74_7);
    }
    if (track == (s32)this->unk74_7) {
        chmusicmenu_playTrack(this, track, 1.5f);
    } else {
        this->unk64_19 = TRUE;
        this->actorDataf[5] = 2.0f;
    }
    this->unk74_7 = track;
}

void chmusicmenu_stopTrack(Actor *arg0) {
    if (arg0->unk64_20) {
        func_800FECB8(5);
        arg0->unk64_20 = FALSE;
        comusic_requestThemeRefresh();
        comusic_fadeTrack(arg0->unk74_7, 0, 0x14D);
        comusic_stopTrackWhenSilent(arg0->unk74_7);
        arg0->unk74_7 = 0;
        flag_setValueFalse(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
    }
}

void chmusicmenu_updateMenuEvent(Actor *arg0, s32 arg1, s32 arg2, u32 arg3) {
    switch (arg3) {
        case 4:
            if (comusic_hasTrackBeenHeard((D_808014F4_chmusicmenu[arg0->actorData[6]].unk0)[arg2].unk0)) {
                if (!arg0->unk64_19 && arg2 != arg0->actorData[0]) {
                    _gcnewoption_setOptionHighlight(arg1, arg2, 1);
                    if (arg0->actorData[0] != -1) {
                        _gcnewoption_setOptionHighlight(arg1, arg0->actorData[0], 0);
                    }
                    arg0->actorData[2] = arg2;
                    arg0->actorData[0] = arg2;
                    arg0->actorData[1] = arg0->actorData[6];
                    chmusicmenu_selectTrack(arg0);
                }
            } else {
                soundEffect_play(0xF);
            }
            break;
        case 3:
            arg0->actorData[6] = arg2;
            chmusicmenu_setMenuState(arg0, 2);
            break;
        case 0:
            chmusicmenu_updateSelection(arg0, arg1);
            break;
        case 5:
            if (!arg0->unk64_19) {
                _gcnewoption_enterSelectionState(actor_getAdditionalMem(arg0, 1), 1);
            }
            break;
        case 2:
            switch (arg0->unk70_10) {
                case 1:
                    chmusicmenu_setMenuState(arg0, 3);
                    break;
                case 2:
                    chmusicmenu_setMenuState(arg0, 1);
                    break;
            }
            break;
    }
}

void chmusicmenu_setMenuState(Actor *arg0, s32 arg1) {
    switch (arg0->unk70_10) {
        case 2:
            _gcnewoption_freeActor(arg0, 1);
            break;
        case 1:
            _gcnewoption_freeActor(arg0, 1);
            arg0->actorData[0] = -1;
            arg0->unk64_19 = FALSE;
            if (arg1 == 3) {
                _capod_entrypoint_22();
                event_sendToAllActors(0x6E, 0);
            }
            break;
        case 5:
            character_setControlStateWithPosition(character_getActiveIndex(), 2, arg0->position);
            _capod_entrypoint_21(arg0->marker, arg0->marker, 0x11, 4);
            arg0->actorData[4] = 0;
            arg0->unk58 = 10.0f;
            break;
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
        case 1: {
            void *options;

            _gcnewoption_initActor(arg0, 1, _gcnewoption_setNoTitle, 0, 0x1850);
            options = actor_getAdditionalMem(arg0, 1);
            _gcnewoption_setLayout(options, 0x41, 0x22, 0x20, 0.8f, 1.0f);
            _gcnewoption_setOptionCount(options, 5);
            _gcnewoption_setTotalOptionCount(options, 0xC);
            _gcnewoption_setMode(options, 0);
            chmusicmenu_updateOptions(arg0, options);
            _gcnewoption_setTitleScroll(options, 0, 1, 3, 4.0f);
            _gcnewoption_start(options);
            break;
        }
        case 2: {
            void *options;

            _gcnewoption_initActor(arg0, 1, _gcnewoption_setNoTitle, 0, chmusicmenu_getSongTextId(arg0->actorData[6]));
            options = actor_getAdditionalMem(arg0, 1);
            _gcnewoption_setLayout(options, 0x41, 0x22, 0x20, 0.8f, 1.0f);
            _gcnewoption_setOptionCount(options, (D_808014F4_chmusicmenu[arg0->actorData[6]].unk4 < 5) ? D_808014F4_chmusicmenu[arg0->actorData[6]].unk4 : 5);
            _gcnewoption_setTotalOptionCount(options, D_808014F4_chmusicmenu[arg0->actorData[6]].unk4);
            _gcnewoption_setMode(options, 2);
            chmusicmenu_updateOptions(arg0, options);
            _gcnewoption_setTitleScroll(options, 0, 1, 3, 4.0f);
            if (arg0->actorData[1] == arg0->actorData[6] && arg0->actorData[2] != -1) {
                arg0->actorData[0] = arg0->actorData[2];
            }
            _gcnewoption_start(options);
            break;
        }
        case 4:
            arg0->actorData[1] = arg0->actorData[2] = -1;
            break;
        case 3:
            character_setControlState(character_getActiveIndex(), 0);
            chmusicmenu_stopTrack(arg0);
            arg0->actorData[6] = arg0->actorData[1] = arg0->actorData[2] = -1;
            break;
        case 5: {
            f32 sp34[3];

            _gccubesearch_findNearestPosition3D(sp34, 0x299, arg0->position);
            activePlayer_resetDrone();
            func_8008F8D8(1);
            activePlayer_setDroneCallback(func_8010D5DC, arg0->marker);
            func_8008F938(1);
            activePlayer_droneToPositionAtSpeed(sp34, 400.0f);
            break;
        }
    }
}

void chmusicmenu_actor1A5_init(Actor *actor) {
    s32 i;

    actor->actorData[6] = -1;
    actor->unk74_7 = 0;
    actor->actorData[0] = -1;
    i = 0;
    actor_setDrawListMask(actor, 9);
    if (cheat_isActive(5)) {
        chmusicmenu_setMenuState(actor, 4);
    } else if (flag_getValue(FLAG_344_FTT_JRL_JUKEBOX_IS_BROKEN)) {
        chmusicmenu_setMenuState(actor, 6);
    } else {
        chmusicmenu_setMenuState(actor, 7);
    }
    for (; D_808012A0_chmusicmenu[i] != 0x9A; i++);
    flag_setValue(FLAG_53E_JUKEBOX_SONG_UNLOCKED_SM_MAIN + i, flag_getValue(FLAG_043_PROGRESS_DEFEATED_HAG_1));
}

void chmusicmenu_actor1A5_update(Actor *arg0) {
    switch (arg0->unk70_10) {
        case 4:
            if (actor_isWithinActiveRegion(arg0)) {
                if (!flag_getValue(FLAG_3E1_UNK)) {
                    chmusicmenu_setMenuState(arg0, 5);
                    flag_setValueTrue(FLAG_3E1_UNK);
                } else if (controller_getButtonFrames(0, 1)) {
                    chmusicmenu_setMenuState(arg0, 5);
                }
            }
            break;
        case 2:
            if (arg0->unk64_19 && timer_reachedZero_dupe(&arg0->actorDataf[5])) {
                chmusicmenu_playTrack(arg0, arg0->unk74_7, 0);
                arg0->unk64_19 = FALSE;
            }
            /* fallthrough */
        case 1:
            if (arg0->unk74_7) {
                if (comusic_isTrackQueued(arg0->unk74_7) && !arg0->unk64_19) {
                    chmusicmenu_updateTrack(arg0);
                }
                if (timer_reachedZero_dupe(&arg0->unk58)) {
                    chmusicmenu_updateCutscene(arg0);
                }
            }
            _gcnewoption_update(actor_getAdditionalMem(arg0, 1));
            break;
        case 3:
            chmusicmenu_setMenuState(arg0, 4);
            break;
        case 7:
            if (actor_isWithinActiveRegion(arg0)) {
                _subaddiedialog_show(arg0->marker, 0x1048, 0xF, arg0->position, 0x6F);
                flag_setValueTrue(FLAG_344_FTT_JRL_JUKEBOX_IS_BROKEN);
                chmusicmenu_setMenuState(arg0, 6);
            }
            break;
    }
}

void chmusicmenu_actor1A5_free(Actor *arg0) {
    chmusicmenu_stopTrack(arg0);
    if (arg0->unk70_10 == 1 || arg0->unk70_10 == 2) {
        _gcnewoption_freeActor(arg0, 1);
    }
}

void chmusicmenu_actor1A5_draw(Actor *arg0, s32 arg1) {
    void *temp_v0;

    if (actor_getDrawListIndex() == 0) {
        if ((s32)arg0->unk70_10 < 6) {
            modelRender_setAppendageVisibility(1, 0);
            modelRender_setAppendageVisibility(2, 1);
        } else {
            modelRender_setAppendageVisibility(1, 1);
            modelRender_setAppendageVisibility(2, 0);
        }
        func_80101870(arg0, arg1);
        return;
    }
    temp_v0 = actor_getAdditionalMem(arg0, 1);
    if (temp_v0 != NULL) {
        _gcnewoption_draw(temp_v0, arg1);
    }
}

s32 chmusicmenu_actor1A5_eventHandler(Actor *this, s32 arg1, Struct_chmusicmenu_arg2 arg2) {
    switch (arg1) {
        case 0x20:
            chmusicmenu_updateMenuEvent(this, event_getPointerArg(), arg2.unk0, arg2.unk2);
            return 1;
        case 0x32:
            chmusicmenu_setMenuState(this, 1);
            return 1;
    }
    return 0;
}

ActorData* chmusicmenu_actor1A5_getActorData()
{
    return &D_8080157C_chmusicmenu;
}

ActorData* chmusicmenu_actor531_getActorData()
{
    return &D_808015C4_chmusicmenu;
}

s32 chmusicmenu_actor534_eventHandler(Actor *arg0, s32 arg1, u32 arg2) {
    s32 sp40[14];
    s32 count;
    s32 i;
    s32 isSet;

    switch (arg1) {
        case 0x95:
            if (!cheat_isActive(5) || !flag_getValue(FLAG_0C0_UNK) || _glcutDll_isSpecialCutsceneActive()) {
                actor_mark_delete(arg0);
            } else {
                arg0->unk64_16 = FALSE;
            }
            return 1;
        case 0x6E:
            isSet = arg2 & 1;
            if (arg0->unk64_16 = isSet) {}
            if (isSet && arg0->unk74_7 != 0x33) {
                count = 0;
                for (i = 0; i < 14; i++) {
                    if (!flag_getValue(i + 1)) {
                        sp40[count++] = i;
                    }
                }
                if (count == 0) {
                    for (i = 0; i < 14; i++) {
                        flag_setValueFalse(i + 1);
                    }
                    i = rand_iBounded(0, 14);
                } else {
                    i = sp40[rand_iBounded(0, count)];
                }
                flag_setValueTrue(i + 1);
                func_80102424(arg0, i + 1);
            }
            return 1;
    }
    return 0;
}

ActorData* chmusicmenu_actor534_getActorData()
{
    return &D_8080160C_chmusicmenu;
}
