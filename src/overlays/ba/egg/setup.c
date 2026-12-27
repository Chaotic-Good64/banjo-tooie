#include "ba/egg/setup.h"

extern s32 D_80800860_baeggsetup;


void sfxsource_setSoundListPitch(f32);
void sfxsource_setSoundListVolume(s32);
void sfxsource_setSoundId(s32);
s32 sfxsource_playPooled(s32, s32, f32*, s32*);


s32 baeggsetup_getStructSize() 
{
    return 0x28;
}

s32 baeggsetup_isMoveAllowed(PlayerState* arg0) {
    return bs_hasCurrentStateFlags(arg0, 2) == 0;
}

void baeggsetup_spawnRearEgg(s32 arg0)
{
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    PlayerState* temp_v0;

    temp_v0 = character_getPlayerState(arg0);
    ml_vec3f_copy(sp54, temp_v0->eggSetup);
    ml_vec3f_copy(sp3C, temp_v0->eggSetup->unkC);
    ml_vec3f_copy(sp48, temp_v0->eggSetup->unk18);
    switch (temp_v0->eggSetup->unk24)
    {
        case 1:
            _cheggnormal_spawnRearEgg(sp54, sp3C, sp48, arg0);
            return;
        case 2:
            _cheggfire_spawnRearEgg(sp54, sp3C, sp48, arg0);
            return;
        case 3:
            _cheggice_spawnRearEgg(sp54, sp3C, sp48, arg0);
            return;
        case 4:
            _chegggrenade_spawnRearEgg(sp54, sp3C, sp48, arg0);
            return;
        case 5:
            _bababykaz_lockControls(temp_v0);
            _cheggclockwork_spawnEgg(sp54, sp3C, sp48, arg0, baeggsetup_isMoveAllowed(temp_v0));
            return;
        case 7:
            _chegggolden_spawnRearEgg(sp54, sp3C, sp48, arg0);
        default:
            return;
    }
}

void baeggsetup_fireRearEgg(PlayerState* arg0, s32 arg1, f32 arg2, f32 arg3)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];
    f32 temp_f2;

    player_removeEgg(arg0);
    player_getCoords(arg0, sp28);
    sp28[1] += arg2;
    ml_vec3f_copy(sp4C, sp28);
    player_getRotation(arg0, sp40);
    sp40[1] = ml_normalizeAngle_f(sp40[1] + 180.0f);
    ml_vec3f_getVecFromYaw(sp34, sp40[1], arg3);
    ml_vec3f_add(sp28, sp34);
    sp40[1] += ((rand_f() * 6.0f) - 3.0f);
    ml_vec3f_getVecFromYaw(sp34, sp40[1], 200.0f);
    sp34[1] = (rand_f() * 20.0f) + 700.0f;
    ml_vec3f_copy(arg0->eggSetup->unk0, sp4C);
    ml_vec3f_copy(arg0->eggSetup->unkC, sp28);
    ml_vec3f_copy(arg0->eggSetup->unk18, sp34);
    arg0->eggSetup->unk24 = arg1;
    _chbaddiesetup_addCallbackWithArg(&_baeggsetup_spawnRearEgg, arg0->unk184);
}

void baeggsetup_spawnEggOfType(s32 arg0, s32 arg1, f32* arg2, f32* arg3, f32* arg4) {
    PlayerState* sp34;

    sp34 = character_getPlayerState(arg0);
    switch (arg1)
    {
        case 1:
            _cheggnormal_spawnEgg(arg2, arg3, arg4, arg0);
            return;
        case 2:
            _cheggfire_spawnEgg(arg2, arg3, arg4, arg0);
            return;
        case 3:
            _cheggice_spawnEgg(arg2, arg3, arg4, arg0);
            return;
        case 4:
            _chegggrenade_spawnEgg(arg2, arg3, arg4, arg0);
            return;
        case 5:
            _bababykaz_lockControls(sp34);
            _cheggclockwork_spawnEgg(arg2, arg3, arg4, arg0, baeggsetup_isMoveAllowed(sp34));
            return;
        case 7:
            _chegggolden_spawnEgg(arg2, arg3, arg4, arg0);
            return;
        case 6:
            _cheggproximity_spawnEgg(arg2, arg3, arg4, arg0);
        default:
            return;
    }
}
void baeggsetup_spawnStoredEgg(s32 arg0) {
    BaEggSetup* temp_a2;

    temp_a2 = character_getPlayerState(arg0)->eggSetup;
    baeggsetup_spawnEggOfType(arg0, temp_a2->unk24, temp_a2->unk0, temp_a2->unkC, temp_a2->unk18);
}

void baeggsetup_fireForwardEgg(PlayerState* arg0, s32 arg1, f32 arg2, f32 arg3)
{
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];

    player_removeEgg(arg0);
    player_getCoords(arg0, sp20);
    sp20[1] += arg2;
    ml_vec3f_copy(sp44, sp20);
    player_getRotation(arg0, sp38);
    ml_vec3f_getVecFromYaw(sp2C, sp38[1], arg3);
    ml_vec3f_add(sp20, sp2C);
    sp38[1] = sp38[1]; // TODO: why is this swc1 here?
    ml_vec3f_getVecFromYaw(sp2C, sp38[1], 800.0f);
    sp2C[1] = 0.0f;
    ml_vec3f_copy(arg0->eggSetup->unk0, sp44);
    ml_vec3f_copy(arg0->eggSetup->unkC, sp20);
    ml_vec3f_copy(arg0->eggSetup->unk18, sp2C);
    arg0->eggSetup->unk24 = arg1;
    _chbaddiesetup_addCallbackWithArg(_baeggsetup_spawnStoredEgg, arg0->unk184);
}

void baeggsetup_fireEggWithVectors(PlayerState* arg0, s32 arg1, f32* arg2, f32* arg3, f32* arg4)
{
    player_removeEgg(arg0);
    ml_vec3f_copy(arg0->eggSetup->unk0, arg2);
    ml_vec3f_copy(arg0->eggSetup->unkC, arg3);
    ml_vec3f_copy(arg0->eggSetup->unk18, arg4);
    arg0->eggSetup->unk24 = arg1;
    _chbaddiesetup_addCallbackWithArg(&_baeggsetup_spawnStoredEgg, arg0->unk184);
}

void baeggsetup_queueCharacterCallback(PlayerState* arg0, s32* arg1) {
    _chbaddiesetup_addCallbackWithArg(arg1, arg0->unk184);
}

void baeggsetup_playEggTypeSound(PlayerState* arg0, s32 arg1)
{

    s32 sp2C;
    f32 sp28;
    s32 pad;
    f32 sp18[3];
    sp2C = 0;
    sp28 = 1.0f;
    switch (arg1)
    {
        case 1:
            sp2C = 0x443E;
            break;
        case 2:
            sp2C = 0x4590;
            break;
        case 3:
            sp2C = 0x4597;
            break;
        case 4:
            sp2C = 0x4591;
            break;
        case 5:
            sp2C = 0x458F;
            break;
        case 6:
            sp2C = 0x458F;
            break;
        case 7:
            sp2C = 0x443E;
            break;
    }
    if (sp2C != 0)
    {
        player_getCoords(arg0, sp18);
        basfx_adjustForDragonKazooie(&sp2C, &sp28);
        sfxsource_setSoundListPitch(sp28);
        sfxsource_setSoundListVolume(0x7FFF);
        sfxsource_setSoundId(sp2C);
        sfxsource_playPooled(0xB, -1, sp18, &D_80800860_baeggsetup);
    }
}

void baeggsetup_playRearEggSound(PlayerState* arg0)
{
    s32 sp2C;
    f32 sp28;
    s32 temp_v0;
    f32 sp18[3];

    sp2C = 0;
    sp28 = 1.4f;
    temp_v0 = player_getCurrentEggType(arg0);
    switch (temp_v0)
    {
        case 1:
            sp2C = 0x42B;
            break;
        case 2:
            sp2C = 0x42B;
            break;
        case 3:
            sp2C = 0x42B;
            break;
        case 4:
            sp2C = 0x42B;
            break;
        case 5:
            sp2C = 0x42B;
            break;
        case 6:
            sp2C = 0x42B;
            break;
        case 7:
            sp2C = 0x42B;
            break;
    }
    if (sp2C != 0) 
    {
        player_getCoords(arg0, sp18);
        basfx_adjustForDragonKazooie(&sp2C, &sp28);
        sfxsource_setSoundListPitch(sp28);
        sfxsource_setSoundListVolume(0x6D60);
        sfxsource_setSoundId(sp2C);
        sfxsource_playPooled(0xB, -1, sp18, &D_80800860_baeggsetup);
    }
}

void baeggsetup_playSelectionSound(PlayerState* arg0)
{
    f32 sp1C[3];

    player_getCoords(arg0, sp1C);
    sfxsource_setSoundListPitch(1.0f);
    sfxsource_setSoundListVolume(0x7FFF);
    sfxsource_setSoundId(0x4A5);
    sfxsource_playPooled(0xA, -1, sp1C, &D_80800860_baeggsetup);
}
