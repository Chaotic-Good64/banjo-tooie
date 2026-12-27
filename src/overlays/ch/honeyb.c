#include "ch/honeyb.h"
#include "gameflags.h"

extern ActorData D_80801020_chhoneyb;
extern ActorData D_80801068_chhoneyb;
extern s32 D_808010B0_chhoneyb;
extern f32 D_808010C0_chhoneyb[];
extern s32 D_808010D0_chhoneyb;

void chhoneyb_updateProgress(Actor*);
void chhoneyb_updateExpression(Actor*);
void chhoneyb_handleDialogResult(Actor* arg0, s32 arg1, s32 arg2);
s32 chhoneyb_updateLoopSound(Actor*);
s32 chhoneyb_getHoneyCount();
s32 chhoneyb_getChallengeLevel();
s32 chhoneyb_getHoneyThreshold(s32);
s32 chhoneyb_getHoneyNeeded(void);
s32 chhoneyb_getNextThreshold(void);

ActorData* chhoneyb_getActorData(void) 
{
    return &D_80801020_chhoneyb;
}

ActorData* chhoneyb_getActorData2(void) 
{
    return &D_80801068_chhoneyb;
}

void chhoneyb_showDialog(Actor* arg0, s32 arg1, s32 arg2)
{
    _subaddiedialog_show(arg0->marker, arg1, arg2, arg0->position, 0x9B);
    func_80102424(arg0, 2);
}

void chhoneyb_updateHoneyCount(Actor* arg0)
{
    s32 var_s0;

    arg0->actorData[4] = 0;
    arg0->actorData[5] = 0;
    var_s0 = chhoneyb_getChallengeLevel() + 1;

    while (_gcextra_getMaxHoneyUpgrades() >= var_s0)
    {
        if ((chhoneyb_getHoneyCount() - (s32)arg0->actorData[5]) >= chhoneyb_getHoneyThreshold(var_s0))
        {
            arg0->actorData[4] = (arg0->actorData[4] + 1);
            arg0->actorData[5] = (chhoneyb_getHoneyThreshold(var_s0) + arg0->actorData[5]);
        }
        var_s0 += 1;
    }

    _subaddieitem_setType(&((unkSubGameStruct*)actor_getAdditionalMem(arg0, 1))->unk18, arg0->actorData[5]);
}

void chhoneyb_startChallenge(Actor* arg0)
{
    s32 temp_v0;

    func_80090708(2);
    func_80102424(arg0, 3);
    arg0->actorDataf[7] = 1.0f;
    arg0->unk58 = 0.25f;
    temp_v0 = activePlayer_getMaxHealth();
    arg0->actorData[6] = temp_v0;
    arg0->actorData[3] = (s32)(arg0->actorData[4] + temp_v0);
    arg0->unk74_30 = 0;
    func_800FC6B0(0xA);
}

void chhoneyb_initChallenge(Actor* arg0)
{
    s32 temp[3];
    f32 sp28[3];

    if (_subaddiemarker_getPoints(arg0, 0x1C1, sp28, 1) != 0)
    {
        ml_vec3f_copy(&arg0->actorData[0], sp28);
    }
    _subaddieitem_init(&((unkSubGameStruct*)actor_getAdditionalMem(arg0, 1))->unk18, 0x4B7, 0x258, 3);
    chhoneyb_updateHoneyCount(arg0);
    _susubgame_init(arg0, (unkSubGameStruct*)actor_getAdditionalMem(arg0, 1), 0);
    _susubgame_setViewBounds((unkSubGameStruct*)actor_getAdditionalMem(arg0, 1), &D_808010B0_chhoneyb);
    player_setHealthHudHidden(1);
}

void chhoneyb_freeChallenge(Actor* arg0)
{
    if (_suexpression_get(arg0) != NULL)
    {
        _suexpression_free(arg0, 0);
    }
    if (_susubgame_getState(arg0, actor_getAdditionalMem(arg0, 1)) != 0)
    {
        _susubgame_stopCameras(arg0, actor_getAdditionalMem(arg0, 1));
    }
}

void chhoneyb_update(Actor* arg0)
{
    f32 sp34[3];

    chhoneyb_updateExpression(arg0);
    _sudeflect_updateCylinderCollisions(arg0->position, 400.0f, 0.0f, 80.0f, 0xE);
    chhoneyb_updateLoopSound(arg0);
    activePlayer_setHealthHudVisible(arg0->unk70_10 == 1);
    switch (arg0->unk70_10)
    {
    case 1:
        if (_glcutDll_isSpecialCutsceneActive() == 0)
        {
            inventory_showValue(0x49);
            if (arg0->actorData[4] == 0)
            {
                if (chhoneyb_getChallengeLevel() < _gcextra_getMaxHoneyUpgrades())
                {
                    hud_setItemValue(0x107, chhoneyb_getNextThreshold(), 0);
                }
            }
        }
        if (_subaddiedialog_isPlayerPressingButtonInRange(arg0->position, 0x258, 0x3C, 0) != 0)
        {
            if (chhoneyb_getChallengeLevel() >= _gcextra_getMaxHoneyUpgrades())
            {
                _susubgame_setPlayerViews(arg0, (unkSubGameStruct*)actor_getAdditionalMem(arg0, 1), 3, 0, 0);
                chhoneyb_showDialog(arg0, 0x1521, 0xF);
                return;
            }
            if (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG) != 0)
            {
                chhoneyb_handleDialogResult(arg0, 0x1519, 0);
                return;
            }
            _susubgame_setPlayerViews(arg0, actor_getAdditionalMem(arg0, 1), 3, 0, 0);
            chhoneyb_showDialog(arg0, 0x1519, 0xF);
            return;
        }
        return;
    case 4:
        if (arg0->unk74_29)
        {
            _susubgame_setPlayerViews(arg0, actor_getAdditionalMem(arg0, 1), 3, 0, 0);
            chhoneyb_showDialog(arg0, 0x1518, 0xF);
            return;
        }
        break;
    case 5:
        actor_getCenterPosition(arg0, sp34);
        if (_subaddieitem_updateInteraction(arg0, sp34, &((unkSubGameStruct*)actor_getAdditionalMem(arg0, 1))->unk18) != 0)
        {
            chhoneyb_showDialog(arg0, 0x1553, 0xF);
            return;
        }
        break;
    case 3:
        hud_setItemFlag(0, arg0->actorDataf[7]);
        hud_setItemValue(0x119, arg0->actorData[6], arg0->actorData[3]);
        if (hud_isOnScreen(0x119) != 0)
        {
            if (arg0->actorDataf[7] < 1.0f)
            {
                arg0->actorDataf[7] += (time_getDelta() * 2/*.0f*/);
                if (arg0->actorDataf[7] > 1.0f)
                {
                    arg0->actorDataf[7] = 1.0f;
                    gcsfx_playWithPitch(0x66C, ml_map_f(*(s32*)&arg0->actorData[6], 1/*.0f*/, 10.0f, 0.8f, 1.5f), 0x7D00);
                }
            }
            if (timer_reachedZero(&arg0->unk58) != 0)
            {
                if ((s32)arg0->actorData[6] >= (s32)arg0->actorData[3])
                {
                    chhoneyb_updateProgress(arg0);
                    func_80090708(0);
                    func_80102424(arg0, 1);
                    return;
                }
                arg0->actorData[6]++;
                arg0->actorDataf[7] = 0.0f;
                arg0->unk58 = 0.75f;
            }
        }
        break;
    }
}

void chhoneyb_updateProgress(Actor* arg0)
{
    _gcextra_addHoneyUpgrades(arg0->actorData[4]);
    player_requestHealthHudSwitch(activePlayer_getTransformation());
    chhoneyb_updateHoneyCount(arg0);

    event_sendToActorsOfType(0x4B8, 0x23, chhoneyb_getChallengeLevel());
}

void chhoneyb_updateExpression(Actor* arg0)
{
	SUEXPRESSION_STRUCT_2* sp1C;
	s32 sp18;
	f32 temp_f0;

	if (sp1C) {}
	sp1C = _suexpression_get(arg0);
	sp18 = FALSE;
	if (sp1C == NULL)
	{
		return;
	}

	if (actor_getAnimIndex(arg0) == 0x4AD)
	{
		temp_f0 = actor_getAnimTimer(arg0);
		if ((temp_f0 < 0.12f) || (temp_f0 > 0.97f) || actor_isAnimTimerInRange(arg0, 0.55f, 0.7f))
		{
			sp18 = TRUE;
		}
	}
	if (sp18)
	{
		_suexpression_setPlayerGazeSuppression(sp1C, 1);
	}
	_suexpression_update(sp1C, arg0->marker, 0);
}

void chhoneyb_handleDialogResult(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 sp2C;
    s32 sp28;
    s32 temp_v0;

    sp2C = 0;
    sp28 = 0xF;
    switch (arg1)
    {
    case 0x1518:
        flag_setValueTrue(FLAG_4E9_FTT_HONEY_B);
    case 0x1519:
        flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
        temp_v0 = arg0->actorData[4];
        if (temp_v0 == 0)
        {
            if (chhoneyb_getHoneyNeeded() == 1)
            {
                sp2C = 0x151F;
            }
            else
            {
                sp2C = 0x1520;
            }
        }
        else if (temp_v0 == 1) {
            sp2C = 0x151A;
        }
        else {
            sp2C = 0x151B;
        }
        _susubgame_setPlayerViews(arg0, actor_getAdditionalMem(arg0, 1), 3, 1, 0);
        break;
    case 0x151A:
    case 0x151B:
        sp2C = 0x151C;
        break;
    case 0x151C:
        if (arg2 == 1) {
            sp2C = 0x151D;
        }
        else {
            sp2C = 0x151E;
        }
        sp28 = 0x4E;
        break;
    case 0x151D:
        _subaddieitem_lockControls(&((unkSubGameStruct*)actor_getAdditionalMem(arg0, 1))->unk18);
        _susubgame_setPlayerViews(arg0, actor_getAdditionalMem(arg0, 1), 2, 1, 0);
        func_80102424(arg0, 5);
        break;
    case 0x1553:
        _susubgame_stopCameras(arg0, actor_getAdditionalMem(arg0, 1));
        chhoneyb_startChallenge(arg0);
        break;
    default:
        _susubgame_stopCameras(arg0, actor_getAdditionalMem(arg0, 1));
        func_80102424(arg0, 1);
        break;
    }
    if (sp2C != 0)
    {
        chhoneyb_showDialog(arg0, sp2C, sp28);
    }
}


s32 chhoneyb_getEventValue(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x1520) 
    {
        return chhoneyb_getHoneyNeeded();
    }

    if (arg1 == 0x151B) 
    {
        return arg0->actorData[4];
    }

    return -1;
}

s32 chhoneyb_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        chhoneyb_handleDialogResult(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        break;
    case 0x30:
        return chhoneyb_getEventValue(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
    case 0x32:
        activePlayer_checkInterrupt(0x8D);
        arg0->unk74_29 = 1;
        break;
    case 0x52:
        _gcdialogcamera_setScaledView(D_808010C0_chhoneyb, arg0->scale);
        break;
    case 0xB:
        return 3;
    case EVENT_95_ACTOR_SPAWNED:
        _suexpression_setGazeAngleLimits(_suexpression_initActorData(arg0, 0, 0x9B), 60.0f, 20.0f);
        if ((flag_getValue(FLAG_4E9_FTT_HONEY_B) == 0) && (_glcutDll_isSpecialCutsceneActive() == 0))
        {
            activePlayer_resetDrone();
            activePlayer_setDroneCallback(&func_8010D5DC, arg0->marker);
            func_8008F8D8(1);
            activePlayer_droneToPositionAtSpeed(&arg0->actorData[0], 300.0f);
            _susubgame_switchPlayerToUcam(arg0, actor_getAdditionalMem(arg0, 1), 1, 0x60, 0);
            func_80102424(arg0, 4);
        }
        break;
    case 0x57:
        return _susubgame_handleDialogCamera(arg0, actor_getAdditionalMem(arg0, 1), arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 0x10);
    default:
        return 0;
    }
    return 1;
}

s32 chhoneyb_updateLoopSound(Actor* arg0)
{
   return _subaddieaudioloop_update(arg0, arg0->position, 1, &D_808010D0_chhoneyb);
}

s32 chhoneyb_getHoneyCount()
{
    return inventory_getValue(0x49);
}

s32 chhoneyb_getChallengeLevel()
{
    return _gcextra_getHoneyUpgrades();
}

s32 chhoneyb_getHoneyThreshold(s32 arg0) 
{
    if ((arg0 <= 0) || (_gcextra_getMaxHoneyUpgrades() < arg0))
    {
        return -1;
    }
    return (arg0 * 2) - 1;
}

s32 chhoneyb_getHoneyNeeded(void) 
{
    s32 sp1C;
    sp1C = chhoneyb_getHoneyThreshold(chhoneyb_getChallengeLevel() + 1);
    return sp1C - chhoneyb_getHoneyCount();
}

s32 chhoneyb_getNextThreshold(void)
{
    return chhoneyb_getHoneyThreshold(chhoneyb_getChallengeLevel() + 1);
}

void chhoneyb_setPhysicsRadius(Actor* arg0) 
{
    actor_setCollisionScale(arg0, 0.7f);
}

void chhoneyb_pushPlayerOut()
{
    player_pushOutOfActorSphere();
}

s32 chhoneyb_eventCallback(Actor *this, s32 arg1, s32 arg2) {
    void *unused = &arg2;

    switch (arg1) {
    case 0x95:
        if (chhoneyb_getChallengeLevel() >= (s32)this->unk74_7 - 0x32 || _glcutDll_isSpecialCutsceneActive()) {
            actor_mark_delete(this);
        }
        break;
    case 0x29:
        actor_startAnimation(2);
        break;
    case 0x2A:
        actor_stopAnimation(2);
        break;
    case 0x1F:
        actor_updateAnimation(this, 2, arg2);
        modelRender_setAppendageVisibility(3, 0);
        break;
    case 0x23:
        if (arg2 >= (s32)this->unk74_7 - 0x32) {
            _subaddiefade_startFadeOut(this);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

f32 _scinfobar_getSize(s32);
void draw_setScale(f32);

void chhoneyb_drawProgress(GraphicsBuffers *arg0, s32 arg1, s32 arg2, s32 arg3) {
    ImageStruct *image;
    s32 time;
    s32 width;
    s32 alpha;
    s32 x;
    s32 previous;
    s32 count;
    s32 total;
    s32 i;
    s32 color;
    s32 position[2];
    f32 scale;
    f32 progress;

    image = asset_load(0xB4D);
    time = _scinfobar_getAnimatedValue(arg1);
    scale = _scinfobar_getSize(arg1);
    count = _scinfobar_getStyle(arg1);
    progress = *(f32 *)&count;
    count = _scinfobar_getCount(arg1);
    total = _scinfobar_getTotalValue(arg1);
    i = 0;
    width = (i * 0x14 + 0x28) * scale;
    if (time < width) {
        alpha = (1.0f - ((f32)(width - time) / width)) * 256.0f;
    } else {
        alpha = 0x100;
    }
    for (i = total - 1; i >= 0; i--) {
        x = (i * 0x14 + 0x28) * scale;
        color = alpha * 0xFF;
        if (i < count) {
            if (count - 1 == i && progress < 1.0f) {
                i--;
                previous = (i * 0x14 + 0x28) * scale;
                i++;
                x = previous + progress * (x - previous);
            }
            if (time < x) {
                x = time;
            }
            draw_setAlpha(color >> 8);
            draw_setScale(scale);
            position[0] = (arg2 + x) * 4;
            position[1] = arg3 * 4;
            draw_2D_Image(arg0, image, 0, position);
        }
    }
}
