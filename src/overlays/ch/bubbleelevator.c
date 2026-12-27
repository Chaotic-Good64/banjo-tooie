#include "ch/bubbleelevator.h"

#define ELEVATOR_DATA(arg0) ((BubbleElevatorActorData*)(arg0->actorData))

extern f32 func_80013970(f32);
extern f32 func_800138D0(f32);
extern BubbleWarpData D_80800C20_chbubbleelevator[2];
extern u32 D_80800C50_chbubbleelevator[2];
extern ActorData D_80800C58_chbubbleelevator;

//Setup
void chbubbleelevator_init(Actor* arg0)
{
    s32 sp24;
    Prop* temp_v0;
    s32 var_a1;
    MapId temp_v0_2;

    ELEVATOR_DATA(arg0)->unkC = arg0->position[1];
    temp_v0 = _nodeprop_findByActorIdAndActorPosition(0x299, arg0);
    if (temp_v0 != 0)
    {
        _nodeprop_getPosition(temp_v0, ELEVATOR_DATA(arg0)->unk0);
    }
    temp_v0_2 = map_getCurrent();
    if (temp_v0_2 != MAP_136_CCL_CLOUD_CUCKOOLAND) //If Map is not CCL
    {
        if (temp_v0_2 == MAP_15A_IOH_WASTELAND) //If Map is Wasteland
        {
            arg0->unk79_4 = 0;
        }
    }
    else //If Map is CCL
    {
        arg0->unk79_4 = 1;
    }
    //If world 7 is unlocked
    if (_sujiggy_isWorldDoorAvailable(7) != 0)
    {
        flag_setValueTrue(FLAG_399_PROGRESS_OPENED_WORLD_CCL);
    }
    //Check if the World Open Cheat is active
    var_a1 = cheat_isActive(0xB) != 0;
    if (var_a1 != 0)
    {
        var_a1 = _glcutDll_isCutsceneActive(0x81) == 0;
    }
    sp24 = var_a1;
    //Check the world 7 unlock flag if false
    if ((flag_getValue(FLAG_399_PROGRESS_OPENED_WORLD_CCL) == 0) && (var_a1 == 0))
    {
        chbubbleelevator_setState(arg0, 8);
    }
    //0x6CA Controls whether the elevator is used when entering a level with an elevator
    else if (flag_getValue(FLAG2_6CA_USING_BUBBLEELEVATOR) != 0)
    {
        chbubbleelevator_setState(arg0, 1);
    }
    else
    {
        chbubbleelevator_setState(arg0, 4);
    }
    arg0->unk50 = 0.0f;
    arg0->unk54 = 0.0f;
}

//Functionality Update
void chbubbleelevator_update(Actor* arg0) 
{
    s32 sp44;
    f32 sp38[3];

    chbubbleelevator_updateHeight(arg0);
    switch (arg0->unk70_10)
    {
    case 1:
        if (timer_reachedZero_dupe(&arg0->unk58) != 0)
        {
            chbubbleelevator_setState(arg0, 2);
        }
        _subaddieaudioloop_update(arg0, arg0->position, 1, D_80800C50_chbubbleelevator);
        _subaddieaudioloop_setPitch(arg0, ml_mapEaseInOut_f(arg0->unk58, 0.0f, 5.0f, D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk10, D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk14));
        character_warpToPosition(character_getActiveIndex(), arg0->position);
        return;
    case 2:
        character_warpToPosition(character_getActiveIndex(), arg0->position);
        return;
    case 3:
        if (ELEVATOR_DATA(arg0)->unk1C < 1.0f)
        {
            _sudeflect_updateSphereCollisions(arg0->position, 75.0f, 140.0f, 0x1E);
        }
        if (timer_reachedZero_dupe(&ELEVATOR_DATA(arg0)->unk1C) != 0)
        {
            chbubbleelevator_setState(arg0, 4);
            return;
        }
    default:
        return;
    case 4:
        sp44 = 0;
        //Are we touching the bubble
        if (actor_isWithinActiveRegion(arg0) != 0)
        {
            //Check if we're banjo and kazooie
            if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_BK) != 0)
            {
                chbubbleelevator_setState(arg0, 5);
            }
            else
            {
                //Have we been told about the bubble only being accessible as banjo and kazooie
                if (flag_getValue(FLAG2_6EA_BUBBLE_AS_BK_WARNING) == 0)
                {
                    //Set the listened to flag and talk to player
                    flag_setValueTrue(FLAG2_6EA_BUBBLE_AS_BK_WARNING);
                    _subaddiedialog_show(arg0->marker, 0x1229, 3, arg0->position, 0x6F);
                }
                sp44 = 1;
            }
        }
        else
        {
            sp44 = 1;
        }
        //Repel the player if they're not banjo and kazooie
        if (sp44 != 0)
        {
            _sudeflect_updateSphereCollisions(arg0->position, 75.0f, 140.0f, 0x1E);
            return;
        }
        break;
    case 5:
        //Used when doing the little popup animation when getting into the bubble
        //Get Player Coordinates
        character_getCoords(character_getActiveIndex(), sp38);
        //If the player coordinates is within 50.0f of the bubble start moving bubble
        if (position_isWithinRangeOf(arg0->position, 50.0f, sp38) != 0)
        {
            chbubbleelevator_setState(arg0, 6);
            return;
        }
        break;
    case 6:
        //Wait for a few seconds before initiating warp
        if (timer_reachedValueInc(&arg0->unk58, 4.75f) != 0)
        {
            chbubbleelevator_setState(arg0, 7);
        }
        _subaddieaudioloop_update(arg0, arg0->position, 1, D_80800C50_chbubbleelevator);
        _subaddieaudioloop_setPitch(arg0, ml_mapEaseInOut_f(arg0->unk58, 0.0f, 5.0f, D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk10, D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk14));
        //Set Player Position to the bubble's position
        character_warpToPosition(character_getActiveIndex(), arg0->position);
        return;
    case 7:
        timer_reachedValueInc(&arg0->unk58, 5.0f);
        chbubbleelevator_setState(arg0, 1);
        _subaddieaudioloop_update(arg0, arg0->position, 1, D_80800C50_chbubbleelevator);
        _subaddieaudioloop_setPitch(arg0, ml_mapEaseInOut_f(arg0->unk58, 0.0f, 5.0f, D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk10, D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk14));
        //Set Player Position to the bubble's position
        character_warpToPosition(character_getActiveIndex(), arg0->position);
        return;
    case 9:
        if (timer_reachedZero_dupe(&ELEVATOR_DATA(arg0)->unk10) != 0)
        {
            //Set World Unlocked True
            flag_setValueTrue(FLAG_399_PROGRESS_OPENED_WORLD_CCL);
            chbubbleelevator_setState(arg0, 4);
        }
        arg0->scale = ml_mapEaseInOut_f(ELEVATOR_DATA(arg0)->unk10, ELEVATOR_DATA(arg0)->unk14, 0.0f, 0.05f, 1.0f);
        break;
    }
}

void chbubbleelevator_setState(Actor* arg0, s32 arg1)
{
  int new_var2;
  Actor *new_var;
  f32 sp2C;
  switch (arg1)
  {
    case 1:
        arg0->unk58 = 5.0f;
        chbubbleelevator_updateHeight(arg0);
        character_checkInterrupt(character_getActiveIndex(), 0x7C);
        character_warpToPosition(character_getActiveIndex(), arg0->position);
        ml_vec3f_assign_value(&sp2C, 0.0f, ml_getYawBetween(arg0->position, ELEVATOR_DATA(arg0)->unk0), 0.0f);
        character_setRotation(character_getActiveIndex(), &sp2C);
        character_setFlag(character_getActiveIndex(), 0);
        _capod_entrypoint_13(arg0->marker, arg0->marker, D_80800C20_chbubbleelevator[(u32) arg0->unk79_4].unk0, 0x2001);
        arg0->unk6C_0 = video_getFrameInterval();
        video_setFrameInterval(3);
        new_var2 = 0;
        ELEVATOR_DATA(arg0)->unk1C = new_var2;
        _subaddieDll_entrypoint_4(arg0, 1U);
        func_800FC6B0(0x4A);
        break;

    case 3:
        gcsfx_playPacked(0x665F44B1);
        //Set Bubble Flag False
        flag_setValueFalse(FLAG2_6CA_USING_BUBBLEELEVATOR);
        arg0->unk58 = 0.0f;
        chbubbleelevator_updateHeight(arg0);
        character_startDroneLaunch(character_getActiveIndex(), ELEVATOR_DATA(arg0)->unk0, 840.0f, -1500.0f);
        ELEVATOR_DATA(arg0)->unk1C = 2.0f;
        arg0->unk50 = 3.0f;
        _subaddieaudioloop_freeActorSource(arg0);
        comusic_stopTrack(0x4A);
        character_setFlag(character_getActiveIndex(), 1);
        break;

    case 4:
        ELEVATOR_DATA(arg0)->unk1C = 0.0f;
        arg0->unk58 = 0.0f;
        _subaddieDll_entrypoint_4(arg0, 0U);
        if (arg0->unk6C_0 != 0)
        {
            video_setFrameInterval(arg0->unk6C_0);
        }
        break;

    case 5:
        //Entering Bubble
        gcsfx_playPacked(0x7FF194D5);
        //Move the character towards the bubble
        character_startDroneLaunch(character_getActiveIndex(), arg0->position, 840.0f, -1500.0f);
        new_var = arg0;
        _subaddieDll_entrypoint_4(new_var, 1U);
        break;

    case 6:
        //Moving Bubble
        gcsfx_playPacked(0x665F44B1);
        func_800FC6B0(0x4A);
        //Set Bubbled Flag True
        flag_setValueTrue(FLAG2_6CA_USING_BUBBLEELEVATOR);
        arg0->unk58 = 0.0f;
        chbubbleelevator_updateHeight(arg0);
        //Set Bubbled Animation State
        character_checkInterrupt(character_getActiveIndex(), 0x7C);
        character_setFlag(character_getActiveIndex(), 0);
        //Move Player to bubble position
        character_warpToPosition(character_getActiveIndex(), arg0->position);
        //Set Cutscene camera
        _capod_entrypoint_13(arg0->marker, arg0->marker, D_80800C20_chbubbleelevator[(u32) arg0->unk79_4].unk1, 0x4001);
        arg0->unk6C_0 = video_getFrameInterval();
        video_setFrameInterval(3);
        arg0->unk50 = 3.0f;
        break;

    case 7:
        //Reached end of bubble route
        //Warp the player
        _gcgoto_warpToMap(D_80800C20_chbubbleelevator[(u32) arg0->unk79_4].mapId, D_80800C20_chbubbleelevator[(u32) arg0->unk79_4].entranceId);
        _subaddieaudioloop_freeActorSource(arg0);
        comusic_stopTrack(0x4A);
        break;

    case 8:
        //The world is not unlocked
        func_80103110(arg0, 0);
        break;

    case 9:
        func_80103110(arg0, 1);
        _subaddieDll_entrypoint_4(arg0, 1U);
        arg0->scale = 0.05f;
        arg0->unk50 = 3.0f;
        ELEVATOR_DATA(arg0)->unk10 = ELEVATOR_DATA(arg0)->unk14;
        gcsfx_playPacked(0x7FFF468B);
        break;

  }
  //Delete The Bubble
  func_80101FDC(arg0, (u32) arg1);
}

//Update bubble vertical position
void chbubbleelevator_updateHeight(Actor* arg0)
{
    arg0->position[1] = ml_mapEaseInOut_f(arg0->unk58, 0.0f, 5.0f, 0.0f, D_80800C20_chbubbleelevator[arg0->unk79_4].unkC) + ELEVATOR_DATA(arg0)->unkC;
}

s32 chbubbleelevator_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 7:
        ELEVATOR_DATA(arg0)->unk14 = arg2;
        chbubbleelevator_setState(arg0, 9);
        return 1;
    case 11:
        //Triggered on bubble reaching the destination
        if (arg2 == D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk0)
        {
            //Exit Bubble
            chbubbleelevator_setState(arg0, 3);
        }
        //If we're in CCL and Canary Mary is not in CCL
        if ((map_getCurrent() == MAP_136_CCL_CLOUD_CUCKOOLAND) && (arg2 == D_80800C20_chbubbleelevator[(u32)arg0->unk79_4].unk0 && (flag_getValue(FLAG_504_PROGRESS_CANARY_MARY_IN_CCL) == 0)))
        {
            return event_sendToActorsOfType(0x383, 0xB, arg2);
        }
        return 2;
    default:
        return 0;
    }
}

//Draw Update
void chbubbleelevator_draw(Actor* arg0, s32 arg1) {
    f32 sp5C;
    f32 sp58;
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp38[2];

    if (arg0->unk70_10 != 8)
    {
        timer_reachedZero_dupe(&arg0->unk50);
        arg0->unk54 += (time_getDelta() * ml_map_f(arg0->unk50, 0.0f, 3.0f, 1.0f, 3.0f));
        if (arg0->unk54 > 1.0f)
        {
            arg0->unk54 = (arg0->unk54 - 1.0f);
        }
        sp5C = arg0->unk54 * 360.0f;
        sp58 = ml_map_f(arg0->unk50, 0.0f, 3.0f, 0.075f, 0.200000003f);
        ml_vec3f_copy(sp4C, arg0->position);
        sp4C[1] += 75.0f;
        camera_getCoords(sp40);
        ml_getAnglesBetween(sp4C, sp40, sp38);
        ml_getOffsetFromRotation(sp40, sp38, 75.0f);
        ml_vec3f_add(sp4C, sp40);
        sp38[0] = (func_80013970(sp5C) * sp58) + 1.0f;
        sp38[1] = (func_800138D0(sp5C) * sp58) + 1.0f;
        arg0->unk7C_12 = _chbubble_draw(arg1, sp4C, sp38, arg0->scale, 4000.0f);
    }
}

ActorData* chbubbleelevator_getActorData(void)
{
    return &D_80800C58_chbubbleelevator;
}
