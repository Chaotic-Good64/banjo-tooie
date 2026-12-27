#include "ch/jadesnake.h"

extern s32 D_80800938_chjadesnake;
extern ActorData D_808009F4_chjadesnake;

extern s32 D_80800910_chjadesnake;
extern s32 D_80800920_chjadesnake;
extern s32 D_8080092C_chjadesnake;
extern u32 D_80800948_chjadesnake;
extern u32 D_80800958_chjadesnake;
extern s32 D_80800964_chjadesnake;
extern f32 D_808009C0_chjadesnake;
extern u32 D_808009DC_chjadesnake;
extern f32 D_808009E4_chjadesnake[];

void chjadesnake_init(Actor* arg0)
{
    func_8010A85C(arg0, 2);
    if (_glcutDll_isSpecialCutsceneActive() != 0)
    {
        func_80102424(arg0, 9);
        func_8010A85C(arg0, 1);
    }
}

void chjadesnake_spawnCollectable(Actor* arg0)
{
    collectable_spawnItem(MT_SSSLUMBER, 1U, &arg0->actorData[4], 3U, arg0->marker);
    _subaddieaudioquick_playSound(arg0, &arg0->actorData[4], &D_80800938_chjadesnake);
}

int chjadesnake_isSafeLanding(s32 arg0)
{
    s32 currentPlayerIndex;
    s32 playerHorizontalUnk;
    s32 isGrounded;
    s32 justLanded;
    s32 currentHitbox;
    s32 unk;

    currentPlayerIndex = character_getActiveIndex();
    playerHorizontalUnk = character_isHorizontallyStopped(currentPlayerIndex);
    isGrounded = character_isStable(currentPlayerIndex);
    justLanded = character_hasLanded(currentPlayerIndex);
    currentHitbox = character_getFloorSurfaceType(currentPlayerIndex) == 0x10;
    unk = character_canReadInput(currentPlayerIndex);
    //This is if we're in the hitbox or above it something to that effect
    if (!currentHitbox) {
        return 0;
    }

    //Wake up the snake
    return unk && (justLanded || isGrounded && !playerHorizontalUnk);
}

void chjadesnake_update(Actor* arg0)
{
    f32 sp54[3];
    s32 sp50;
    s32 sp4C;
    s32 temp_v0;
    f32 sp44;
    f32 sp38[3];
    Actor* temp_v0_2;

    sp50 = collectable_isCollected(0xAU, 1U);
    sp4C = collectable_isSpawned(0xAU, 1U);
    player_getCachedCoords(sp54);
    switch (arg0->unk70_10)
    {
    case 1:
        if ((arg0->unk7C_12) && (sp50 == 0) && (sp4C == 0))
        {
            collectable_spawnItem(0xAU, 1U, &arg0->actorData[0], 3U, arg0->marker);
        }
        temp_v0 = actor_findReachedAnimTime(arg0, &D_808009C0_chjadesnake);
        if (temp_v0 != 0)
        {
            sfxsource_setSoundId(temp_v0 & 1 ? 0x5C6 : 0x5C7);
            _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800964_chjadesnake);
        }
        if ((sp50 == 0) && (sp4C != 0) && (chjadesnake_isSafeLanding(arg0) != 0))
        {
            _subaddieaudioquick_playSound(arg0, &sp54, &D_80800910_chjadesnake);
            activePlayer_setControlStateAtPosition(2, arg0->position);
            func_8010A85C(arg0, 1);
            func_80102424(arg0, 2);
            if (flag_getAndSetValue(FLAG2_677_UNK, 1) == 0)
            {
                arg0->unk64_20 = 1;
                _capod_entrypoint_13(arg0->marker, NULL, 2U, 0x10U);
            }
            else
            {
                arg0->unk64_20 = 0;
            }
        }
        break;
    case 2:
        if (sp50 != 0)
        {
            func_8010A85C(arg0, 2);
            func_80102424(arg0, 1);
            func_80090708(0);
        }
        if (actor_isAnimAt(arg0, 0.73f) != 0)
        {
            collectable_despawn(0xA, 1);
            _subaddieaudioquick_playSound(arg0, arg0->position, &D_8080092C_chjadesnake);
        }
        if (actor_isAnimStopped(arg0) != 0)
        {
            if (flag_getValue(FLAG_434_FTT_MT_SSSLUMBER) != 0)
            {
                func_80102424(arg0, 3);
                func_80090708(0);
            }
            else
            {
                flag_setValueTrue(FLAG_434_FTT_MT_SSSLUMBER);
                _subaddiedialog_show(arg0->marker, 0xF3CU, 0xCU, arg0->position, 0x46U);
                func_80102424(arg0, 5);
            }
        }
        break;
    case 6:
        _capod_entrypoint_14();
        func_80090708(0);
        func_80102424(arg0, 3);
        break;
    case 3:
        sp44 = actor_getAnimTimer(arg0);
        player_getCachedCoords(sp38);
        if ((character_getFloorSurfaceType(character_getActiveIndex()) != 0x10) && (sp38[1] < 1160.0f))
        {
            func_80102424(arg0, 4);
            if (arg0->unk64_20)
            {
                _capod_entrypoint_13(arg0->marker, NULL, 0U, 0x10U);
            }
        }
        if ((sp44 > 0.13f) && (sp44 < 0.64f))
        {
            _subaddieaudioloop_update(arg0, arg0->position, 1U, &D_80800948_chjadesnake);
        }
        _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, &D_80800958_chjadesnake, &D_808009DC_chjadesnake);
        break;
    case 4:
        if ((actor_isAnimAt(arg0, 0.18f) != 0) && (sp4C == 0))
        {
            if (flag_getValue(FLAG_435_UNK) != 0)
            {
                chjadesnake_spawnCollectable(arg0);
            }
            else
            {
                flag_setValueTrue(FLAG_435_UNK);
                _subaddiedialog_show(arg0->marker, 0xF3DU, 0xCU, arg0->position, 0x46U);
                func_80102424(arg0, 7);
            }
        }
        if (actor_isAnimStopped(arg0) != 0)
        {
            if (flag_getValue(FLAG_435_UNK) == 0)
            {
                func_80102424(arg0, 7);
            }
            else
            {
                func_8010A85C(arg0, 2);
                func_80102424(arg0, 1);
            }
        }
        if ((sp50 == 0) && (sp4C != 0) && (chjadesnake_isSafeLanding(arg0) != 0))
        {
            _subaddieaudioquick_playSound(arg0, &sp54, &D_80800910_chjadesnake);
            activePlayer_setControlStateAtPosition(2, arg0->position);
            func_8010A85C(arg0, 1);
            func_80102424(arg0, 2);
            actor_setAnimTimer(arg0, 0.57f);
        }
        break;
    case 7:
        if (sp4C == 0)
        {
            chjadesnake_spawnCollectable(arg0);
        }
        break;
    case 8:
        if (actor_isAnimStopped(arg0) != 0)
        {
            if (sp4C != 0)
            {
                func_8010A85C(arg0, 2);
                func_80102424(arg0, 1);
            }
            else
            {
                chjadesnake_spawnCollectable(arg0);
                func_80090708(0);
                func_80102424(arg0, 4);
            }
        }
        break;
    }
    if ((arg0->unk6C_0) && (collectable_getMarkerForJiggy(0xAU, 1U) != 0))
    {
        temp_v0_2 = actorList_getFromMarker(collectable_getMarkerForJiggy(0xAU, 1U));
        ml_vec3f_add(temp_v0_2->position, (f32*)&temp_v0_2->actorData[4]);
        arg0->unk6C_0--;
        if (arg0->unk6C_0 == 2)
        {
            _subaddieaudioquick_playSound(temp_v0_2, temp_v0_2->position, &D_80800920_chjadesnake);
            return;
        }
        if (arg0->unk6C_0 == 0)
        {
            ml_vec3f_copy(temp_v0_2->position, arg0->actorDataf);
            func_80102FE8(temp_v0_2, 1);
            actor_updateMarkerTransform(temp_v0_2);
        }
    }
}

void chjadesnake_handleDialogueEnded(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 != 0xF3C)
    {
        if (arg1 == 0xF3D)
        {
            func_80102424(arg0, 8);
        }
    }
    else
    {
        func_80102424(arg0, 6);
    }
}

void chjadesnake_draw(Actor* arg0, GraphicsBuffers* arg1)
{
    func_80101870(arg0, arg1);
    if (arg0->unk7C_12)
    {
        refPoints_getPosition(refPoints_getBuffer(), 4, &arg0->actorData[0]);
        refPoints_getPosition(refPoints_getBuffer(), 5, &arg0->actorData[4]);
    }
}

s32 chjadesnake_eventHandler(Actor* arg0, s32 arg1, u32 arg2)
{
    Actor* temp_v0;
    // FAKE
    if (arg0);

    switch (arg1)
    {
    case 0xD:
        if ((arg0->unk70_10) != 1)
        {
            temp_v0 = actorList_getFromMarker(event_getPointerArg());
            ml_getdiff_vec3f(&temp_v0->actorData[4], &arg0->actorData[0], &arg0->actorData[4]);
            //Apply Scale
            ml_vec3f_apply_scale(&temp_v0->actorData[4], 0.14285715f);
            arg0->unk6C_0 = 7;
            func_80102FE8(temp_v0, 0);
        }
        break;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        chjadesnake_handleDialogueEnded(arg0, ((s16*)(&arg2))[0], ((s16*)(&arg2))[1]);
        break;
    case 0x52:
        _gcdialogcamera_setScaledView(D_808009E4_chjadesnake, arg0->scale);
        break;
    default:
        return 0;
    }
    return 1;
}

ActorData* chjadesnake_getActorData(void) 
{
    return &D_808009F4_chjadesnake;
}
