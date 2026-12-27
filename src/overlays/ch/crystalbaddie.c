#include "common.h"

extern ActorData D_80800664_chcrystalbaddie;
ActorData* chcrystalbaddie_getActorData()
{
    return &D_80800664_chcrystalbaddie;
}
void _subaddierouteDll_initSearchResult(Actor *, void *, f32 *);
void* actor_getAdditionalMem(Actor*, u32);
typedef struct { u8 pad0[0x24]; f32 unk24; u8 pad28[4]; f32 unk2C; } Struct_chcrystalbaddie_actor_init;
void chcrystalbaddie_init(Actor *arg0) {
    _subaddierouteDll_initSearchResult(arg0, actor_getAdditionalMem(arg0, 0), arg0->position);
    ((Struct_chcrystalbaddie_actor_init *)arg0)->unk2C = 0.0f;
    ((Struct_chcrystalbaddie_actor_init *)arg0)->unk24 = 0.0f;
}

void player_getCachedCoords(f32*);
s32 timer_reachedZero(f32*);
s32 _subaddieaudioquick_playAtAnimTime(Actor*, f32*, u32*, f32);
s32 actor_isAnimStopped(Actor*);
f32 _subaddiejoy_updateStickMovement(Actor*, f32*, s32);
void func_80102BF8(Actor*, f32, f32, f32);
void actor_moveWithScale(Actor*, u32, f32);
s32 _subaddierouteDll_isUpdateFrame(Actor*);
f32 func_80102D78(Actor*, f32*);
s32 _subaddierouteDll_findOpenRouteDirection(Actor*, void*, f32, f32, f32, s32);
void _subaddierouteDll_updateIdealYaw(Actor*, void*, s32, f32, f32, f32);
f32 ml_moveTowards_f(f32, f32, f32);
f32 time_getDelta(void);
s32 actor_updateMovement(Actor*, s32);
int rand_percentChance(f32);
s32 func_8010C9B0(f32 *pos, s32 range);
s32 actor_isWithinActiveRegion(void *arg0);

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u8 pad8[4];
    s32 unkC;
} Struct_chcrystalbaddie_mem;

extern u32 D_808006AC_chcrystalbaddie;
void chcrystalbaddie_setState(Actor *this, s32 arg1);
void chcrystalbaddie_playFootstep(s32 arg0);
s32 chcrystalbaddie_isReadyToChase(Actor *);

void chcrystalbaddie_update(Actor *this) {
    Struct_chcrystalbaddie_mem *mem;
    f32 sp38;

    mem = actor_getAdditionalMem(this, 0);
    player_getCachedCoords(this->actorDataf);
    timer_reachedZero(&this->unk58);
    switch (this->unk70_10) {
    case 1:
        if (this->unk64_29) {
            chcrystalbaddie_setState(this, 2);
        } else if (chcrystalbaddie_isReadyToChase(this)) {
            chcrystalbaddie_setState(this, 2);
        }
        break;
    case 2:
        _subaddieaudioquick_playAtAnimTime(this, this->position, &D_808006AC_chcrystalbaddie, 0);
        if (actor_isAnimStopped(this)) {
            chcrystalbaddie_setState(this, 3);
        }
        break;
    case 3:
        if (this->unk64_29) {
            sp38 = _subaddiejoy_updateStickMovement(this, &this->unk54, 3);
            this->actorDataf[3] = this->actorDataf[5];
            func_80102BF8(this, 0.2f, 8.0f, 500.0f);
            actor_moveWithScale(this, 0x205015, sp38);
        } else {
            if (_subaddierouteDll_isUpdateFrame(this)) {
                this->unk54 = func_80102D78(this, this->actorDataf);
                _subaddierouteDll_findOpenRouteDirection(this, mem, this->rotation[1], this->unk54, 200.0f, 0x5800);
                mem->unkC = mem->unk6;
            }
            _subaddierouteDll_updateIdealYaw(this, mem, mem->unkC, 0.15f, 8.0f, 200.0f);
            this->actorDataf[3] = ml_moveTowards_f(this->actorDataf[3], this->actorDataf[5], time_getDelta() * 400.0f);
            actor_updateMovement(this, 0x305115);
            if (_subaddierouteDll_isUpdateFrame(this) && rand_percentChance(0.2f) && (!func_8010C9B0(this->position, 0x4B0) || !actor_isWithinActiveRegion(this))) {
                chcrystalbaddie_setState(this, 4);
            }
        }
        chcrystalbaddie_playFootstep((s32)this);
        break;
    case 4:
        if (actor_isAnimStopped(this)) {
            chcrystalbaddie_setState(this, 1);
            this->unk58 = 1.4f;
        }
        break;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chcrystalbaddie_eh_arg2;

void chcrystalbaddie_spawnDeathEffects();
void chcrystalbaddie_spawnImpact();

s32 chcrystalbaddie_eventHandler(Actor *this, s32 arg1, Struct_chcrystalbaddie_eh_arg2 arg2) {
    switch (arg1) {
        case 0x90:
            chcrystalbaddie_spawnImpact(this);
            break;
        case 0x40:
            chcrystalbaddie_spawnDeathEffects(this, *(s32 *)&arg2);
            break;
        case 2:
            if (!_subaddieDll_updateSurfaceRegion(this)) {
                actor_setStorageState(this, 1);
            }
            break;
        case 0x95:
            _subaddierouteDll_cacheRouteNodes(this);
            break;
        default:
            return 0;
    }
    return 1;
}

void chcrystalbaddie_free(s32 arg0) 
{
}

void chcrystalbaddie_draw(s32 arg0, s32 arg1) {
    modelRender_setAppendageVisibility(3, 1);
    func_80101870(arg0, arg1);
}

f32 rand_fBounded(f32, f32);

void chcrystalbaddie_setState(Actor *this, s32 arg1) {
    func_80102424(this, arg1);
    switch (arg1) {
        case 1:
            break;
        case 3:
            *(f32 *)((u8 *)this + 0x2C) = rand_fBounded(400.0f, 450.0f);
            *(f32 *)((u8 *)this + 0x24) = 0.0f;
            break;
    }
}

s32 _suchase_isNearestActor(Actor *);
s32 chcrystalbaddie_isReadyToChase(Actor *arg0) {
    if (arg0->unk58 > 0.0f) {
        return 0;
    }
    if (_subaddierouteDll_isUpdateFrame(arg0) && func_8010C9B0(arg0->position, 0x4B0) && _suchase_isNearestActor(arg0) && actor_isWithinActiveRegion(arg0)) {
        return 1;
    }
    return 0;
}

void chcrystalbaddie_playFootstep(s32 arg0)
{
    actor_playFootstep(arg0,0);
}

void _subaddiejoy_playRumble(void *, f32, f32);

typedef struct {
    u8 pad0[0x64];
    u8 unk64;
} Struct_ch_crystalbaddie_arg0;

void chcrystalbaddie_spawnDeathEffects(Struct_ch_crystalbaddie_arg0 *arg0, s32 *arg1) {
    _subaddiejoy_playRumble(arg0, 1.0f, 0.3f);
    _chexploder_queueAtMarkerPosition(arg0, *arg1 + 4, 4);
    arg0->unk64 = (u8) (arg0->unk64 & 0xFFFE);
}

extern s32 D_808006BC_chcrystalbaddie;
extern s32 D_808006CC_chcrystalbaddie;

void chcrystalbaddie_spawnImpact(s32 arg0) {
    s32 temp_a0;
    s32 temp_v0;

    temp_v0 = actorList_getFromMarker(event_getPointerArg());
    _chexploder_setScaledCollisionRadius(temp_v0, 0x14);
    _chexploder_setMaxBounces(temp_v0, 3);
    _chexploder_setAppendageVisibility(temp_v0, 2, 0);
    _chexploder_setAppendageVisibility(temp_v0, 3, 2);
    _chexploder_setParticleEffect(temp_v0, 2, 0x3F000000);
    temp_a0 = temp_v0 + 0x18;
    particleEmitter_spawnFromCommands(temp_a0, temp_a0, 0x3F800000, 4, &D_808006CC_chcrystalbaddie);
    _subaddieaudioquick_playSound(arg0, arg0 + 4, &D_808006BC_chcrystalbaddie);
    if (actor_setStorageState(arg0, 3) == 0) {
        actor_mark_delete(arg0);
    }
}
