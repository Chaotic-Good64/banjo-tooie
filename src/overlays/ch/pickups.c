#include "ch/pickups.h"
#include "gameflags.h"

#define PICKUPS_DATA(arg0) ((PickupsData*)(arg0->actorData))

extern ActorData D_80800790_chpickups;
extern ActorData D_808007D8_chpickups;
extern ActorData D_80800820_chpickups;
extern ActorData D_80800868_chpickups;
extern ActorData D_808008B0_chpickups;
extern ActorData D_808008F8_chpickups;
extern ActorData D_80800940_chpickups;
extern ActorData D_80800988_chpickups;
extern ActorData D_808009D0_chpickups;
extern ActorData D_80800A18_chpickups;
extern ActorData D_80800A60_chpickups;
extern s32 D_80800AA8_chpickups;
extern s32 D_80800AB8_chpickups;

ActorData* chpickups_actor1D9_getActorData(void)
{
    return &D_80800790_chpickups;
}

ActorData* chpickups_actor3CA_getActorData(void)
{
    return &D_808007D8_chpickups;
}

ActorData* chpickups_actor3CB_getActorData(void)
{
    return &D_80800820_chpickups;
}

ActorData* chpickups_actor481_getActorData(void)
{
    return &D_80800868_chpickups;
}

ActorData* chpickups_actor4E2_getActorData(void)
{
    return &D_808008B0_chpickups;
}

ActorData* chpickups_actor4E3_getActorData(void)
{
    return &D_808008F8_chpickups;
}

ActorData* chpickups_actor4E4_getActorData(void)
{
    return &D_80800940_chpickups;
}

ActorData* chpickups_actor4D7_getActorData(void)
{
    return &D_80800988_chpickups;
}

ActorData* chpickups_actor515_getActorData(void)
{
    return &D_808009D0_chpickups;
}

ActorData* chpickups_actor516_getActorData(void)
{
    return &D_80800A18_chpickups;
}

ActorData* chpickups_actor4B7_getActorData(void)
{
    return &D_80800A60_chpickups;
}

s32 chpickups_updateEvent(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case EVENT_3E_ACTOR_TOUCHED:
            chpickups_collect(arg0);
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            if (arg0->unk64_23)
            {
                character_setHeldOffsets(character_getActiveIndex(), 0, 0);
                func_80101FDC(arg0, 3);
            }

            return 1;
        default:
            return 0;
    }
}

void chpickups_collect(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 1:
    case 2:
        if (arg0->unk6C_9 == 0x1D9)
        {
            _fxsparkle_spawnAtPosition(arg0->position, 5U);
            func_800FC6B0(0xE);
        }
        character_incrementInventByProp(character_getActiveIndex(), arg0->unk6C_9);
        actor_mark_delete(arg0);
    }
}

void chpickups_startThrownArc(ActorMarker* arg0, f32* arg1)
{
    Actor* temp_s0;
    s32 sp50[3];
    f32 temp_f0;

    f32 var_f12;
    f32 var_f16;
    f32 var_f14;

    temp_s0 = actorList_getFromMarker(arg0);
    ml_vec3f_to_vec3i(sp50, arg1);
    switch (temp_s0->unk6C_9)
    {
    default:
        activePlayer_consumeHeldProp(temp_s0->unk6C_9);
        break;
    case 0x4E2:
    case 0x4B7:
    case 0x4E3:
    case 0x4E4:
    case 0x515:
    case 0x516:
        break;
    }
    func_80101FDC(temp_s0, 4U);
    ml_vec3f_copy(PICKUPS_DATA(temp_s0)->unk0, arg1);
    PICKUPS_DATA(temp_s0)->unk10[0] = (sp50[0] - temp_s0->position[0]);
    PICKUPS_DATA(temp_s0)->unk10[1] = 28.0f;
    PICKUPS_DATA(temp_s0)->unk10[2] = (sp50[2] - temp_s0->position[2]);
    var_f16 = 0.0f;
    var_f14 = 28.0f;
    var_f12 = temp_s0->position[1];
    while (!(var_f12 < sp50[1] && (var_f14 < 0.0f)))
    {
        temp_f0 = var_f14 - 5.0f;
        var_f14 = temp_f0;
        var_f12 += temp_f0;
        var_f16 += 1.0f;
    }
    PICKUPS_DATA(temp_s0)->unk10[0] = PICKUPS_DATA(temp_s0)->unk10[0] / var_f16;
    PICKUPS_DATA(temp_s0)->unk10[2] = PICKUPS_DATA(temp_s0)->unk10[2] / var_f16;
    ml_vec3f_apply_scale(PICKUPS_DATA(temp_s0)->unk10, 30.0f);
    temp_s0->unk58 = var_f16 * 30.0f;
}

void chpickups_setState(s32 arg0)
{
    func_80101FDC(arg0, 0x2);
}

void chpickups_updateThrownArc(Actor* arg0)
{
    f32 var_f12;
    f32 temp_f0;

    temp_f0 = time_getDelta();
    var_f12 = PICKUPS_DATA(arg0)->unk0[1];
    PICKUPS_DATA(arg0)->unk10[1] -= 150.0f * (30.0f * temp_f0);
    arg0->position[0] += PICKUPS_DATA(arg0)->unk10[0] * temp_f0;
    arg0->position[1] += PICKUPS_DATA(arg0)->unk10[1] * temp_f0;
    arg0->position[2] += PICKUPS_DATA(arg0)->unk10[2] * temp_f0;
    if ((arg0->position[1] < var_f12) && (PICKUPS_DATA(arg0)->unk10[1] < 0.0f))
    {
        switch (arg0->unk6C_9)
        {
        case 0x3CA:
        case 0x3CB:
        case 0x4B7:
        case 0x4D7:
        case 0x4E2:
        case 0x4E3:
        case 0x4E4:
            break;
        case 0x481:
            _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800AA8_chpickups);
            break;
        default:
            _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800AB8_chpickups);
            break;
        }
        arg0->position[1] = var_f12;
        if (arg0->unk70_10 == 4)
        {
            if ((arg0->marker->unk24_22 != 0x37) && (arg0->marker->unk24_22 == 0x67))
            {
                event_sendToActorsOfType(0x4A5, 0x7D, 0);
                actor_mark_delete(arg0);
            }
        }
        arg0->unk64_22 = 0;
        arg0->unk64_23 = arg0->unk64_22;
        func_80101FDC(arg0, 2U);
    }
}

void chpickups_updateHeld(Actor* arg0)
{
    s32 pad;
    f32 sp28[3];
    if (activePlayer_getHeldMarker() != arg0->marker)
    {
        character_showInventByProp(character_getActiveIndex(), arg0->unk6C_9);
        actor_mark_delete(arg0);
        return;
    }
    if (arg0->unk64_22)
    {
        func_800F5D44(character_getActiveIndex(), sp28);
        chpickups_startThrownArc(arg0->marker, sp28);
    }
}

void chpickups_setCollision(Actor* arg0, s32 arg1)
{
    s32 var_v0;

    actor_setCollision(arg0, arg1);
    if ((arg0->unk70_10) == 2)
    {
        var_v0 = 8;
        if (arg1 == 0)
        {
            var_v0 = 0xA;
        }
        _sudeflect_updateCylinderCollisions(arg0->position, actor_getModelHeight(arg0), 0, actor_getModelRadius(arg0), var_v0);
    }
}

void chpickups_update(Actor* arg0)
{

    if (!(arg0->unk64_17))
    {
        switch (arg0->unk70_10)
        {
        case 2:
            break;
        case 5:
            chpickups_setState((s32)arg0);
            break;
        case 1:
            chpickups_updateThrownArc(arg0);
            break;
        case 3:
            chpickups_updateHeld(arg0);
            break;
        case 4:
            chpickups_updateThrownArc(arg0);
            break;
        }
        if (((u32)arg0->marker->unk24_22) == 0x1DD)
        {
            if (flag_getValue(FLAG_05A_PHYSICAL_MT_GoldRelicReturned) != 0)
            {
                chpickups_setCollision(arg0, 0);
                return;
            }
            if (activePlayer_includedInTransformMask(ALLOW_BK | ALLOW_BANJO) != 0)
            {
                chpickups_setCollision(arg0, 1);
                return;
            }
            chpickups_setCollision(arg0, 0);
        }
    }
}

void chpickups_actor4E4_init(Actor* arg0)
{
    arg0->rotation[0] = 0.0f;
}

void chpickups_updateState(s32 arg0)
{
    chpickups_update(arg0);
    _chdoubloon_updateSparkles(arg0);
}
