#include "common.h"
#include "props.h"

typedef struct { u8 pad0[0x1A]; u16 transformationMask; u8 pad1C[8]; u32 flags; } Struct_chswappy_234_data;
s32 character_includedInTransformMask(s32, s32);
ActorMarker *character_getFloorMarker(s32);
s32 character_checkInterruptWithPosition(s32, s32, f32 *);
void chswappy_updateActorState(s32, s32);
void actor_setScale(Actor *, f32);
s32 bs_getSplitStatus(void);
void _subaddiefade_setAlpha(Actor *, s32);
void func_80103110(Actor *, s32);
void actor_enableCollision(Actor *);
void actor_disableCollision(Actor *);

void chswappy_update(Actor *actor);
void func_80105834(Actor *);
void chswappy_draw(Actor *arg0, s32 arg1);
void *func_80108ED0();
void chswappy_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chswappy_eventHandler(Actor *this, s32 arg1, s32 arg2);

s32 D_80800690_chswappy[15] = {
    0x002B0066, 0x0080002C, 0x00000032, 0x00000000, 0x00640000, 0x0027FF38, 0xFF3800C8, 0x00C80022,
    0x004C0066, 0x00260033, 0x00150033, 0x00B30016, 0x00040033, 0x0002011A, 0x00000000,
};

u16 D_808006CC_chswappy[4] = { 0x09E4, 0x09E0, 0x09E2, 0x0000 };

ActorData D_808006D4_chswappy = {
    /*0x0*/ 0x26A,
    /*0x2*/ PROP_158_SWAP_CLOUD,
    /*0x4*/ 0x6FB,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chswappy_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chswappy_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chswappy_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x4400,
    /*0x40*/ chswappy_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chswappy_init(Actor *actor) {
    actor_setScale(actor, actor->scale * 0.6f);
    if (bs_getSplitStatus() == 2) {
        _subaddiefade_setAlpha(actor, 0xFF);
        func_80103110(actor, 1);
        actor_enableCollision(actor);
        chswappy_updateActorState((s32)actor, 1);
    } else {
        _subaddiefade_setAlpha(actor, 0);
        func_80103110(actor, 0);
        actor_disableCollision(actor);
        chswappy_updateActorState((s32)actor, 1);
    }
}

void chswappy_updateActorState(s32 arg0, s32 arg1) {
    func_80101FDC();
    switch (arg1) {                                 /* irregular */
    case 1:
        _subaddieDll_entrypoint_4(arg0, 0);
        /* fallthrough */
    case 2:
    case 3:
        return;
    }
}

s32 _character_findCharOfTransform(TransformationId);
void character_getCoords(s32, f32[3]);
int position_isWithinRangeOf(f32*, f32, f32[3]);
s32 character_existsAtIndex(s32);
s32 character_checkInterrupt(s32, u32);
s32 bs_getSplitStatus(void);
void chswappy_spawnParticles(Actor *, s32);
void _sudeflect_updateCylinderCollisions(f32 *, f32, f32, f32, s32);

void chswappy_update(Actor *actor) {
    s32 sp44 = (s32)actor->unk70_10 == 2;
    f32 sp38[3];
    s32 temp_v0;

    switch (actor->unk70_10) {
        case 1:
            temp_v0 = _character_findCharOfTransform(0xA);
            if (temp_v0 != -1) {
                character_getCoords(temp_v0, sp38);
                if (position_isWithinRangeOf(actor->position, 100.0f, sp38)) {
                    _sudeflect_updateCylinderCollisions(sp38, 125.0f, 0, 40.0f, 0x1C);
                }
            }
            break;
        case 2:
            chswappy_updateActorState((s32)actor, 3);
            break;
        case 3:
            if (!character_existsAtIndex(actor->unk79_4) || character_checkInterrupt(actor->unk79_4, 0x41) == 2) {
                chswappy_updateActorState((s32)actor, 1);
            }
            break;
    }
    if (bs_getSplitStatus() == 2) {
        chswappy_spawnParticles(actor, sp44);
    }
    actor->unk7C_14 = FALSE;
}

void chswappy_checkPlayerInteraction(Actor *actor, Struct_chswappy_234_data *data) {
    s32 index;
    if (data->flags >> 22 != 0) return;
    index = (u32)data->transformationMask >> 5;
    if (character_includedInTransformMask(index, 0x600) == 0) return;
    if (actor->unk74_7 == 0x32 && character_getFloorMarker(index) == NULL) return;
    if (actor->unk70_10 != 3 && character_checkInterruptWithPosition(index, 0x40, actor->position) != 2) return;
    actor->unk79_4 = index;
    chswappy_updateActorState((s32)actor, 2);
}

void chswappy_checkPlayerInteraction(Actor *, Struct_chswappy_234_data *);

s32 chswappy_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    void *unused = &arg2;

    switch (arg1) {
        case 0x95:
            chswappy_updateActorState((s32)this, 1);
            break;
        case 0x16:
            chswappy_updateActorState((s32)this, 1);
            func_80103110(this, 1);
            actor_enableCollision(this);
            _subaddiefade_startFadeIn(this);
            break;
        case 0x17:
            chswappy_updateActorState((s32)this, 1);
            func_80103110(this, 0);
            actor_disableCollision(this);
            _subaddiefade_startFadeOutAndHold(this);
            break;
        case 0x3E:
            chswappy_checkPlayerInteraction(this, (Struct_chswappy_234_data *)arg2);
            break;
        default:
            return 0;
    }
    return 1;
}

void camera_getCoords(f32[3]);
void actorMarker_loadModel(Actor *, s32);

s32 coords_isSphereVisible(s32, f32);
f32 ml_vec3f_distance_sq(f32 a[3], f32 b[3]);

void chswappy_draw(Actor *arg0, s32 arg1) {
    s32 sp34 = coords_isSphereVisible((s32)arg0->position, 300.0f);
    f32 sp28[3];

    actorMarker_loadModel(arg0, arg1);
    if (sp34 && (bs_getSplitStatus() == 2)) {
        camera_getCoords(sp28);
        if (ml_vec3f_distance_sq(arg0->position, sp28) < 6250000.0f) {
            arg0->unk7C_12 = TRUE;
        }
        arg0->unk7C_14 = TRUE;
    }
}

s32 rand_iBounded(s32, s32);
void camera_getCoords(f32[3]);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
f32 rand_fBounded(f32, f32);
void ml_vec3f_add(f32[3], f32[3]);

s32 graphics_getWeatherEmitter(s32);
void particleEmitter_setAsset(s32, s32);
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void func_800BABB8(s32, f32 *, f32 *, f32, s32 *);

void chswappy_spawnParticles(Actor *actor, s32 arg1) {
    f32 spA4[3];
    f32 sp98[3];
    f32 sp8C[3];
    s32 emitter;
    f32 sp7C[3];
    s32 i;

    if (actor->unk7C_12) {
        if (arg1) {
            emitter = graphics_getWeatherEmitter(0x1D);
            particleEmitter_setAsset(emitter, 0x9DE);
        } else {
            i = rand_iBounded(0, 3);
            emitter = graphics_getWeatherEmitter(i + 0x1E);
            particleEmitter_setAsset(emitter, D_808006CC_chswappy[i]);
        }
        camera_getCoords(spA4);
        ml_getAnglesBetween(actor->position, spA4, sp7C);
        ml_vec3f_copy(sp98, actor->position);
        sp98[1] -= 200.0f;
        for (i = 0; i < 2; i++) {
            ml_vec3f_getVecFromYaw(sp8C, sp7C[1] + rand_fBounded(-90.0f, 90.0f), 50.0f);
            ml_vec3f_add(sp8C, actor->position);
            sp8C[1] += -30.0f + rand_fBounded(0.0f, 100.0f);
            func_800BABB8(emitter, sp8C, sp98, 1.0f, D_80800690_chswappy);
        }
    }
}

ActorData* chswappy_getActorData()
{
    return &D_808006D4_chswappy;
}
