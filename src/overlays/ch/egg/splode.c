#include "ch/egg/splode.h"


typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    f32 unkC;
    s32 unk10;
} EggSplodeData;

void cheggsplode_updateBlast(Actor*, s32);
f32 cheggsplode_getBlastRadius(s32);
void cheggsplode_spawnBlastParticles(Actor*);
void cheggsplode_disableDamageForUninterruptible(Actor*, s32);

extern s32 D_808008B0_cheggsplode;
extern s32 D_80800980_cheggsplode;
extern u32 D_808009DC_cheggsplode[3];

extern ActorData D_80800994_cheggsplode;
ActorData* cheggsplode_getActorData()
{
    return &D_80800994_cheggsplode;
}
s32 func_8010CC10(f32 *, f32);
void func_8010CCE0(void);
s32 func_8010CCEC(void);
s32 character_tryPositionalDamageInterrupt(s32, s32, s32, s32, f32 *);
void actor_hitActorsInSphereAsMarker(f32 *, f32, s32, void *, s32, ActorMarker *, s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
f32 time_getDelta(void); //time_getDelta()
s32 game_isMultiplayer();
void collision_setSource(s32, s32);
void collision_clearSource();
void light_setNearFar(s32, f32, f32);
s32 character_existsAtIndex(s32);
extern s32 D_80800820_cheggsplode;
extern s32 D_80800868_cheggsplode;
extern s32 D_808008E0_cheggsplode;
s32 cheggsplode_isDamageTargetAvailable(s32 arg0, s32 arg1);

void cheggsplode_updateBlast(Actor *this, s32 arg1) {
    f32 radius;
    f32 prevTime;
    f32 progress;
    EggSplodeData *mem;
    s32 i;
    s32 owner;
    s32 damage;
    Actor **unused;

    unused = &this;
    mem = actor_getAdditionalMem(this, 0);
    prevTime = mem->unk8;
    mem->unk8 += time_getDelta();
    progress = mem->unk8 * 2.2222223f;
    if (mem->unk8 > 0.12f && prevTime < 0.12f) {
        func_800BABB8(0, this->position, NULL, 1.0f, &D_80800820_cheggsplode);
        func_800BABB8(0, this->position, NULL, 1.0f, &D_80800868_cheggsplode);
        if (!game_isMultiplayer()) {
            func_800BABB8(0, this->position, NULL, 1.0f, &D_808008E0_cheggsplode);
        }
    }
    if (progress > 1.0f) {
        progress = 1.0f;
        this->unk70_10 = 5;
    }
    radius = (mem->unkC - 50.0f) * progress + 50.0f;
    if (mem->unk6 == 0 && character_existsAtIndex(mem->unk0) && func_8010CC10(this->position, radius)) {
        owner = mem->unk0;
        damage = _gcegg_getDamage(mem->unk4);
        func_8010CCE0();
        for (i = func_8010CCEC(); i != -1; i = func_8010CCEC()) {
            if (cheggsplode_isDamageTargetAvailable((s32)this, i)) {
                character_tryPositionalDamageInterrupt(i, owner, damage, 5, this->position);
                cheggsplode_disableDamageForUninterruptible(this, i);
            }
        }
    }
    if (mem->unk6 == 0) {
        collision_setSource(7, this);
        actor_hitActorsInSphereAsMarker(this->position, radius, 2, 0, 0, this->marker, arg1);
        collision_clearSource();
    }
    if (mem->unk10 != 0) {
        light_setNearFar(mem->unk10, 1.5f * radius, 3.5f * radius);
    }
}

s32 cheggsplode_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    EggSplodeData* sp1C;
    s32 temp_v0;

    sp1C = (EggSplodeData*)actor_getAdditionalMem(arg0, 0);
    switch (arg1)
    {
    case 0x9F:
    {
        if (game_isMultiplayer() == 0)
        {
            sp1C->unk6 = 1;
        }
        return 1;
    }
    case EVENT_95_ACTOR_SPAWNED:
    {
        if (mapModel_getLightingType() > 0)
        {
            temp_v0 = light_createNew();
            sp1C->unk10 = temp_v0;
            light_setColors(temp_v0, &D_808009DC_cheggsplode);
            light_setPosition(sp1C->unk10, arg0->position);
        }
        return 1;
    }
    }
    return 0;

}

void cheggsplode_update(Actor* arg0)
{
	EggSplodeData* sp1C;

	sp1C = actor_getAdditionalMem(arg0, 0U);
	switch (arg0->unk70_10)
	{
	case 2:
	case 3:
		cheggsplode_updateBlast(arg0, 0x26F);
		return;
	case 4:
		cheggsplode_updateBlast(arg0, 0x270);
		return;
	case 5:
		if (sp1C->unk10 != 0) {
			sp1C->unk10 = _chlightfader_updateLight(sp1C->unk10, 1.0f, 2);
		}
		actor_mark_delete(arg0);
		return;
	}
}

void cheggsplode_init(Actor* arg0)
{
	EggSplodeData* sp34;
	s32 var_s1;

	sp34 = actor_getAdditionalMem(arg0, 0U);
	var_s1 = sp34->unk0;
	if (character_existsAtIndex(var_s1) == 0)
	{
		var_s1 = character_getActiveIndex();
	}
	sp34->unk8 = 0;
	func_800E1610(0, 20.0f, 0.6f, arg0->position);
	rumble_play(character_getControllerIndex(var_s1), 0.85f, 0.45f, 0.6f);
	arg0->position[1] += 60.0f;
	func_800BABB8(0, arg0->position, NULL, 1.0f, &D_808008B0_cheggsplode);
	if (sp34->unk4 != 5)
	{
		cheggsplode_spawnBlastParticles(arg0);
	}
	sfxsource_playPooled(6, -1, arg0->position, &D_80800980_cheggsplode);
	sp34->unk10 = 0;
	if (character_existsAtIndex(var_s1) != 0)
	{
		cheggsplode_disableDamageForUninterruptible(arg0, var_s1);
	}
}

f32 cheggsplode_getBlastRadius(s32 arg0)
{
	if (character_existsAtIndex(arg0) != 0)
	{
		return character_isInFirstPersonState(arg0) ? 250.0f : 190.0f;
	}
	return 190.0f;
}

void cheggsplode_spawnBlast(s32 arg0, s32 arg1, s32 arg2)
{
    Actor* temp_v0;
    EggSplodeData* temp_v0_2;

    temp_v0 = actor_spawnChild(0x2B2, arg0);
    temp_v0_2 = (EggSplodeData*)actor_getAdditionalMem(temp_v0, 0);
    temp_v0_2->unk6 = 0;
    temp_v0_2->unk4 = arg2;
    temp_v0_2->unk0 = arg1;
    if (arg2 != 4)
    {
        if (arg2 == 6)
        {
            temp_v0->unk70_10 = 3;
            temp_v0_2->unkC = 350.0f;
        }
    }
    else
    {
        temp_v0->unk70_10 = 2;
        temp_v0_2->unkC = cheggsplode_getBlastRadius(arg1);
    }
}

void cheggsplode_spawnBlastAtPosition(f32 arg0[3], f32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    Actor* sp1C;
    EggSplodeData* temp_v0_2;

    sp1C = actor_spawnWithYaw_f32(0x2B2, arg0, arg1);
    temp_v0_2 = (EggSplodeData*)actor_getAdditionalMem(sp1C, 0);
    temp_v0_2->unk0 = arg2;
    temp_v0_2->unk4 = arg3;
    temp_v0_2->unk6 = (arg4 == 0);
    if (arg3 == 5)
    {
        sp1C->unk70_10 = 4;
        temp_v0_2->unkC = cheggsplode_getBlastRadius(arg2);
    }
}

extern s32 D_808009E8_cheggsplode;

void cheggsplode_spawnBlastParticles(Actor *actor) {
    u16 effect;
    s32 emitter;
    emitter = func_800B53A4(6);
    if (actor->unk70_10 == 3) {
        effect = 0x875;
    } else {
        effect = 0x9B1;
    }
    func_800BA670((void *)emitter, effect);
    func_800BABB8(emitter, actor->position, actor->position, 0.25f, &D_808009E8_cheggsplode);
    particleEmitter_emitN(emitter, 6);
}

void cheggsplode_disableDamageForUninterruptible(Actor* arg0, s32 arg1)
{
	if (!game_isMultiplayer() && character_existsAtIndex(arg1) && character_isUninterruptible(arg1))
	{
		((EggSplodeData*)actor_getAdditionalMem(arg0, 0U))->unk6 = 1;
	}
}

s32 cheggsplode_isDamageTargetAvailable(s32 arg0, s32 arg1)
{
    if (character_canReadInput(arg1) == 0)
    {
        return 0;
    }
    return 1;
}
