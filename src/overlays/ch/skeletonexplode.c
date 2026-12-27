#include "common.h"

#include "ch/baddiesetup.h"
#include "ch/skeletonexplode.h"
#include "core1/1E29B60.h"
#include "core1/mlmtx.h"
#include "core2/1E64F00.h"
#include "core2/1E6B900.h"
#include "core2/1E875C0.h"
#include "core2/1E97EF0.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/anctrl.h"
#include "db/skeleton.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24[3];
    f32 unk30[3];
    u8 unk3C;
} Struct_chskeletonexplode_piece;

typedef struct {
    f32 unk0;
    s32 unk4[0x3C];
    u32 unkF4 : 8;
    u32 unkF5 : 8;
    u32 padF6 : 16;
} Struct_chskeletonexplode_mem;

extern s32 D_80801090_chskeletonexplode[];
extern s32 D_808010A8_chskeletonexplode[];
extern s32 D_808010C0_chskeletonexplode[];
extern s32 D_808010D8_chskeletonexplode[];
extern s32 D_808010F0_chskeletonexplode[];
extern s32 D_80801108_chskeletonexplode[];
extern s32 D_80801120_chskeletonexplode[];

void _chskeletonexplode_spawnPieces(void);
void anim_buildModelMatrices(s16, s32, Animation *);
void animMtxList_setBonelessById(s16, s32);
s32 animMtxList_findBoneMtx(s32, s32, s32);
void animMtxList_setBoneMtx(s32, s32, s32, MtxF *);
void animMtxList_freeById(s16);
s32 animMtxList_getSizeById(s16);
void modelRender_setAllAppendageVisibility(void *);
void boneTransformList_getScale(s32, s32, f32 *);
void ml_getRotation(f32 *, f32 *);

void chskeletonexplode_init(Actor *arg0) {
    Struct_chskeletonexplode_mem *mem = actor_getAdditionalMem(arg0, 1);

    arg0->unk58 = 0.0f;
    mem->unk0 = 0.0f;
}

void chskeletonexplode_freeMatrices(Actor *actor) {
    if ((s16)actor->marker->unk10 != 0) {
        animMtxList_freeById(actor->marker->unk10);
        actor->marker->unk10 = 0;
    }
}

void chskeletonexplode_playPieceSound(Actor *actor, f32 *position) {
    Struct_chskeletonexplode_mem *mem = actor_getAdditionalMem(actor, 1);

    if (mem->unk0 > 0.0f) {
        mem->unk0 -= time_getDelta();
        return;
    }
    switch (mem->unkF4) {
        case 0:
            break;
        case 1:
            _subaddieaudioquick_playSound(actor, position, D_80801090_chskeletonexplode);
            break;
        case 2:
            _subaddieaudioquick_playSound(actor, position, D_808010A8_chskeletonexplode);
            break;
        case 3:
            _subaddieaudioquick_playSound(actor, position, D_808010C0_chskeletonexplode);
            break;
        case 4:
            _subaddieaudioquick_playSound(actor, position, D_808010D8_chskeletonexplode);
            break;
        case 5:
            _subaddieaudioquick_playSound(actor, position, D_808010F0_chskeletonexplode);
            break;
        case 6:
            _subaddieaudioquick_playSound(actor, position, D_80801108_chskeletonexplode);
            break;
        case 7:
            _subaddieaudioquick_playSound(actor, position, D_80801120_chskeletonexplode);
            break;
    }
    mem->unk0 = 0.25f;
}

void chskeletonexplode_update(Actor *actor) {
    Struct_chskeletonexplode_piece *piece = actor_getAdditionalMem(actor, 0);
    f32 spB8[3];
    f32 spAC[3];
    f32 spA0[3];
    f32 speed;
    f32 sp90[3];
    f32 sp84[3];
    s32 i;
    s32 done = TRUE;
    f32 dt = time_getDelta();
    f32 length;
    f32 distance;
    f32 *position;

    if (actor->unk58 < 5.0f) {
        actor->unk58 += dt;
    } else {
        _subaddiefade_startFadeOut(actor);
    }
    for (i = 0; i < actor->unk6C_0; i++) {
        if (piece->unk3C != 1) {
            piece++;
            continue;
        }
        ml_getScaledVec3f(spAC, piece->unk24, dt);
        position = actor->position;
        done = FALSE;
        ml_vec3f_sum(spB8, piece->unkC, piece->unk0);
        ml_vec3f_add(spB8, position);
        ml_vec3f_copy(sp90, spB8);
        ml_vec3f_copy(sp84, sp90);
        ml_vec3f_add(sp84, spAC);
        ml_vec3f_add(sp84, spAC);
        if (actor->position[1] - sp84[1] > 2000.0f) {
            piece->unk3C = 2;
        } else if (mapModel_checkFloorCollision(sp90, sp84, spA0, 0x20020)) {
            speed = ml_vec3f_magnitude(piece->unk24);
            length = ml_vec3f_magnitude(spAC) * 2;
            distance = ml_vec3f_distance(sp90, sp84);
            if (distance < length) {
                ml_vec3f_apply_scale(spAC, distance / length * 0.9f);
            }
            ml_vec3f_reflect(piece->unk24, piece->unk24, spA0);
            ml_vec3f_set_length(piece->unk24, speed * 0.35f);
            ml_vec3f_apply_scale(piece->unk30, 0.35f);
            if (speed < 250.0f) {
                piece->unk3C = 2;
            }
            chskeletonexplode_playPieceSound(actor, sp84);
        } else {
            piece->unk24[0] *= 0.95f;
            piece->unk24[2] *= 0.95f;
            piece->unk24[1] += actor->actorDataf[7] * time_getDelta();
            ml_vec3f_add(piece->unk18, piece->unk30);
            ml_vec3f_apply_scale(piece->unk30, 0.99f);
        }
        ml_vec3f_add(piece->unk0, spAC);
        piece++;
    }
    if (done) {
        _subaddiefade_startFadeOut(actor);
    }
}

void chskeletonexplode_copyModel(Actor *actor, Actor *arg1, s32 arg2, s32 arg3) {
    actor->rotation[0] = arg1->rotation[0];
    actor->rotation[2] = arg1->rotation[2];
    actor->rotation[1] = arg1->rotation[1];
    actor->scale = arg1->scale;
    func_80103140(actor, (u16)arg2, arg3);
    actor->unk74_0 = arg1->unk74_0;
    actor->unk7A_9 = arg1->unk7A_9;
    actor->unk7A_12 = arg1->unk7A_12;
}

void chskeletonexplode_setPieceParameters(Actor *arg0) {
    arg0->actorDataf[6] = 15.0f;
    arg0->actorDataf[0] = 15.0f;
    arg0->actorDataf[4] = 800.0f;
    arg0->actorDataf[5] = 1000.0f;
    arg0->actorDataf[7] = -2000.0f;
}

void chskeletonexplode_initAnimatedPieces(Actor *actor, Actor *arg1, f32 *position) {
    s32 skeleton = (s32)modelbin_getSkeleton((ModelBin *)marker_loadModel(actor->marker));
    AnimCtrl *animCtrl = actor_getAnimCtrl(arg1);
    Struct_chskeletonexplode_piece *piece;
    s32 spA0;
    s32 bones;
    s32 bone;
    s32 i;
    s32 pad;
    f32 yaw;
    f32 sp80[3];
    f32 angle;
    s32 pad2[3];

    anim_buildModelMatrices(actor->marker->unk10, skeleton, anctrl_getAnimation(animCtrl));
    spA0 = func_8008C27C(anctrl_getAnimation(animCtrl));
    actor->unk6C_0 = animMtxList_getSizeById(actor->marker->unk10);
    bones = animMtxList_getFromId(actor->marker->unk10);
    actor_resizeAdditionalMem(actor, 0, actor->unk6C_0 * sizeof(Struct_chskeletonexplode_piece));
    piece = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < actor->unk6C_0; i++, piece++) {
        bone = _dbskeleton_getBoneId((SKELETON_STRUCT *)skeleton, i);
        ml_getRotation((f32 *)animMtxList_findBoneMtx(bones, skeleton, bone), piece->unk18);
        animMtxList_getBonePosition(bones, (void *)skeleton, bone, piece->unk0);
        ml_vec3f_sum(sp80, actor->position, piece->unk0);
        yaw = ml_getYawBetween(sp80, position) - actor->rotation[1];
        _dbskeleton_getBonePosition((SKELETON_STRUCT *)skeleton, bone, piece->unkC);
        ml_vec3f_subtract(piece->unk0, piece->unkC);
        angle = rand_fBounded(-20.0f, 20.0f);
        ml_getOffsetFromPitchYaw(piece->unk24, angle + 130.0f, rand_fBounded(-65.0f, 65.0f) + yaw, 1000.0f);
        piece->unk3C = 1;
    }
    for (i = 0; i < actor->unk6C_0; i++) {
        piece = (Struct_chskeletonexplode_piece *)actor_getAdditionalMem(actor, 0) + i;
        if (piece->unk3C == 4) {
            boneTransformList_getScale(spA0, _dbskeleton_getBoneId((SKELETON_STRUCT *)skeleton, i), piece->unk0);
            ml_vec3f_apply_scale(piece->unk0, _dbskeleton_getScale((SKELETON_STRUCT *)skeleton));
        }
    }
}

void chskeletonexplode_initStaticPieces(Actor *actor, Actor *arg1, f32 *position) {
    s32 skeleton = (s32)modelbin_getSkeleton((ModelBin *)marker_loadModel(actor->marker));
    Struct_chskeletonexplode_piece *piece;
    s32 i;
    s32 pad[2];
    f32 yaw;
    f32 sp84[3];
    f32 angle;

    actor->unk6C_0 = _dbskeleton_getBoneCount((SKELETON_STRUCT *)skeleton);
    actor_resizeAdditionalMem(actor, 0, actor->unk6C_0 * sizeof(Struct_chskeletonexplode_piece));
    piece = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < actor->unk6C_0; i++, piece++) {
        _dbskeleton_getBonePosition((SKELETON_STRUCT *)skeleton, _dbskeleton_getBoneId((SKELETON_STRUCT *)skeleton, i), piece->unkC);
        ml_vec3f_clear(piece->unk0);
        ml_vec3f_sum(sp84, piece->unkC, actor->position);
        yaw = ml_getYawBetween(sp84, position);
        piece->unk18[0] = 0.0f;
        piece->unk18[1] = actor->rotation[1];
        piece->unk18[2] = 0.0f;
        angle = rand_fBounded(-20.0f, 20.0f);
        ml_getOffsetFromPitchYaw(piece->unk24, angle + 130.0f, rand_fBounded(-65.0f, 65.0f) + yaw, 1000.0f);
        piece->unk3C = 1;
    }
    actor->rotation[1] = 0.0f;
    actor->rotation[0] = 0.0f;
    actor->rotation[2] = 0.0f;
}

void chskeletonexplode_spawnPieces(ActorMarker *marker, s32 x, s32 y, s32 z, s32 arg4, s32 arg5) {
    ActorMarker *owner = *(ActorMarker **)&marker;
    Actor *sp50;
    Actor *actor;
    Struct_chskeletonexplode_mem *mem;
    s32 i;
    f32 sp38[3];
    Struct_chskeletonexplode_piece *piece;

    sp38[0] = x;
    sp38[1] = y;
    sp38[2] = z;
    sp50 = actorList_getFromMarker(owner);
    actor = actor_spawnChild(0x304, &sp50);
    sp50 = actorList_getFromMarker(owner);
    mem = actor_getAdditionalMem(actor, 1);
    chskeletonexplode_copyModel(actor, sp50, arg4, arg5);
    if ((s16)actor->marker->unk10 == 0) {
        actor->marker->unk10 = animMtxList_newId();
    }
    sp50->unk64_16 = FALSE;
    chskeletonexplode_setPieceParameters(actor);
    if (actor_getAnimCtrl(sp50) != NULL) {
        chskeletonexplode_initAnimatedPieces(actor, sp50, sp38);
        mem->unk4[0] = 0;
    } else {
        chskeletonexplode_initStaticPieces(actor, sp50, sp38);
        mem->unk4[0] = 0;
    }
    mem->unkF4 = 0;
    mem->unkF5 = 0;
    if (owner->unk18_16) {
        event_setPointerArg(actor->marker);
        event_sendToActorByMarker(owner, 0xF, 0);
    }
    piece = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < actor->unk6C_0; i++, piece++) {
        ml_vec3f_apply_scale(piece->unk24, rand_fBounded(actor->actorDataf[4], actor->actorDataf[5]) / 1000.0f);
        piece->unk30[0] = rand_fBounded(actor->actorDataf[6], actor->actorDataf[0]);
        piece->unk30[1] = rand_fBounded(actor->actorDataf[6], actor->actorDataf[0]);
        piece->unk30[2] = rand_fBounded(actor->actorDataf[6], actor->actorDataf[0]);
    }
}

void chskeletonexplode_setScaleRange(Actor *arg0, f32 arg1, f32 arg2) {
    arg0->actorDataf[4] = arg1;
    arg0->actorDataf[5] = arg2;
}

void chskeletonexplode_setVelocityRange(Actor *arg0, f32 arg1, f32 arg2) {
    arg0->actorDataf[6] = arg1;
    arg0->actorDataf[0] = arg2;
}

void chskeletonexplode_setAppendageCount(Actor *actor, s32 index, s32 value) {
    Struct_chskeletonexplode_mem *mem = actor_getAdditionalMem(actor, 1);

    mem->unk4[index] = value;
    if (mem->unk4[0] < index) {
        mem->unk4[0] = index;
    }
}

void chskeletonexplode_setSoundIndex(Actor *arg0, s32 arg1) {
    ((Struct_chskeletonexplode_mem *)actor_getAdditionalMem(arg0, 1))->unkF4 = arg1;
}

void chskeletonexplode_setAlpha(Actor *arg0, s32 arg1) {
    ((Struct_chskeletonexplode_mem *)actor_getAdditionalMem(arg0, 1))->unkF5 = arg1;
}

void chskeletonexplode_spawnAtPosition(s32 *arg0, f32 *position, s32 arg2, s32 arg3) {
    s32 pos[3];

    ml_vec3f_to_vec3i(pos, position);
    _chbaddiesetup_addCallbackWithSixArgs((s32 *)_chskeletonexplode_spawnPieces, *arg0, pos[0], pos[1], pos[2], arg2, (ActorMarker *)arg3);
}

void chskeletonexplode_spawnAtActorPosition(Actor *actor, f32 *position) {
    s32 sp34[3];
    s32 sp30 = actor->marker->unk14;
    s32 sp2C = actor->marker->unk16;

    ml_vec3f_to_vec3i(sp34, position);
    _chbaddiesetup_addCallbackWithSixArgs((s32 *)_chskeletonexplode_spawnPieces, (s32)actor->marker, sp34[0], sp34[1], sp34[2], *(u32 *)&sp30, *(ActorMarker **)&sp2C);
}

void chskeletonexplode_spawnAtCoordinates(Actor *actor, s16 *position) {
    s32 sp34[3];
    s32 sp30 = actor->marker->unk14;
    s32 sp2C = actor->marker->unk16;

    sp34[0] = position[0];
    sp34[1] = position[1];
    sp34[2] = position[2];
    _chbaddiesetup_addCallbackWithSixArgs((s32 *)_chskeletonexplode_spawnPieces, (s32)actor->marker, sp34[0], sp34[1], sp34[2], *(u32 *)&sp30, *(ActorMarker **)&sp2C);
}

void chskeletonexplode_drawPieces(Actor *actor) {
    Struct_chskeletonexplode_mem *mem = actor_getAdditionalMem(actor, 1);
    s32 skeleton = (s32)modelbin_getSkeleton((ModelBin *)marker_loadModel(actor->marker));
    Struct_chskeletonexplode_piece *bone = actor_getAdditionalMem(actor, 0);
    MtxF mtx;
    s32 bone_id;
    s32 temp_s5;
    u32 i;

    actor_preDraw(actor);
    animMtxList_setBonelessById(actor->marker->unk10, skeleton);
    temp_s5 = animMtxList_getFromId(actor->marker->unk10);
    for (i = 0; i < actor->unk6C_0; i++, bone++) {
        bone_id = _dbskeleton_getBoneId((SKELETON_STRUCT *)skeleton, i);
        func_80019CD4();
        mlMtxTranslate(bone->unkC[0], bone->unkC[1], bone->unkC[2]);
        mlMtxTranslate(bone->unk0[0], bone->unk0[1], bone->unk0[2]);
        mlMtxRotatePYR(bone->unk18[0], bone->unk18[1], bone->unk18[2]);
        mlMtxTranslate(-bone->unkC[0], -bone->unkC[1], -bone->unkC[2]);
        mlMtxGet(&mtx);
        animMtxList_setBoneMtx(temp_s5, skeleton, bone_id, &mtx);
    }
    modelRender_setAnimMtxList(temp_s5);
    modelRender_setAllAppendageVisibility(mem->unk4);
    if (mem->unkF5 != 0) {
        modelRender_setAlpha((s32)mem->unkF5, actor->alpha);
    }
}

s32 chskeletonexplode_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x1F:
            chskeletonexplode_drawPieces(actor);
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

extern ActorData D_80801138_chskeletonexplode;
ActorData* chskeletonexplode_getActorData()
{
    return &D_80801138_chskeletonexplode;
}
