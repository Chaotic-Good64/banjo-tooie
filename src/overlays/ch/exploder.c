#include "common.h"

#include "ch/baddiesetup.h"
#include "core1/1E29B60.h"
#include "core1/1E2F380.h"
#include "core1/mlmtx.h"
#include "core2/1E6B900.h"
#include "core2/1E875C0.h"
#include "core2/1E8F430.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EBAA10.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4020.h"
#include "core2/1EE7080.h"
#include "core2/anctrl.h"
#include "db/skeleton.h"
#include "su/baddiefade.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chexploder_arg2;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Struct_chexploder_sound;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 unk12;
    u8 unk13;
    u16 unk14;
    u16 unk16;
    u8 unk18[0x3C];
    s16 unk54;
    u8 unk56;
    f32 unk58;
    f32 unk5C;
} Struct_chexploder_mem;

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24[3];
    s16 unk30;
    s16 unk32;
    s32 unk34_16 : 16;
    u32 unk34_15 : 1;
    u32 unk34_14 : 1;
    u32 unk34_13 : 1;
    u32 pad34_0 : 13;
    u8 unk38;
    u8 unk39;
} Struct_chexploder_piece;

extern Struct_chexploder_sound D_80801B28_chexploder[];
extern s32 D_80801BA0_chexploder[];
extern s32 D_80801BB0_chexploder[];
extern s32 D_80801BD8_chexploder[];
extern s32 D_80801BE4_chexploder[];
extern s32 D_80801BF0_chexploder[];
extern s32 D_80801C00_chexploder[];

void _chexploder_spawnFromActor(void);
void _chexploder_spawnActor(void);
void anim_buildModelMatrices(s16, s32, Animation *);
void anim_poseModelMatrices(s16, s32, Animation *);
void animMtxList_setBonelessById(s16, s32);
s32 animMtxList_findBoneMtx(s32, s32, s32);
void animMtxList_setBoneMtx(s32, s32, s32, MtxF *);
void animMtxList_freeById(s16);
s32 animMtxList_getSizeById(s16);
void *modelbin_getVertexAnimationList(ModelBin *);
s32 mapModel_moveToCollision(f32 *, f32 *, f32 *, s32, f32);
void ml_getRotation(f32 *, f32 *);
s32 chexploder_updatePieces(Actor *actor);
void chexploder_applyPieceTransforms(Actor *actor, ModelBin *model);
void chexploder_playImpactSound(Actor *actor, Struct_chexploder_piece *piece, f32 *position);
void chexploder_spawnPieceParticles(Actor *actor, Struct_chexploder_piece *piece, f32 *position);
void chexploder_setAppendageVisibility(Actor *actor, s32 index, s32 value);

extern ActorData D_80801AE0_chexploder;
ActorData* chexploder_getActorData()
{
    return &D_80801AE0_chexploder;
}
void chexploder_init(s32 arg0) 
{
}

void chexploder_update(Actor *actor) {
    if (actor->unk70_10 == 1) {
        if (chexploder_updatePieces(actor) == 0) {
            func_80101FDC(actor, 2);
            _subaddiefade_startFadeOut(actor);
            actor_setDrawListBit(actor, 2);
        }
    }
}

void chexploder_freeAnimationMatrices(Actor *actor) {
    if ((s16)actor->marker->unk10 != 0) {
        animMtxList_freeById(actor->marker->unk10);
        actor->marker->unk10 = 0;
    }
}

s32 chexploder_eventHandler(Actor *this, s32 arg1, Struct_chexploder_arg2 arg2) {
    Struct_chexploder_mem *mem;

    switch (arg1) {
        case 0xAB:
            actor_drawWithOnscreenEvent(this, (s32)event_getPointerArg());
            break;
        case 0x1F:
            chexploder_applyPieceTransforms(this, *(ModelBin **)&arg2);
            break;
        case 0x95:
            mem = actor_getAdditionalMem(this, 0);
            func_80103140(this, mem->unk14, mem->unk16);
            break;
        default:
            return 0;
    }
    return 1;
}

void chexploder_applyPieceTransforms(Actor *actor, ModelBin *model) {
    s32 skeleton = (s32)modelbin_getSkeleton(model);
    MtxF mtx;
    Struct_chexploder_piece *piece = actor_getAdditionalMem(actor, 1);
    Struct_chexploder_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 bones;
    s32 i;
    f32 scale;

    actor_preDraw(actor);
    animMtxList_setBonelessById(actor->marker->unk10, skeleton);
    bones = animMtxList_getFromId(actor->marker->unk10);
    scale = 1.0f / actor->scale;
    for (i = 0; i < mem->unkE; i++, piece++) {
        func_80019CD4();
        mlMtxTranslate(piece->unkC[0], piece->unkC[1], piece->unkC[2]);
        mlMtxTranslate(piece->unk0[0] * scale, piece->unk0[1] * scale, piece->unk0[2] * scale);
        mlMtxRotatePYR(piece->unk24[0], piece->unk24[1], piece->unk24[2]);
        mlMtxTranslate(-piece->unkC[0], -piece->unkC[1], -piece->unkC[2]);
        mlMtxGet(&mtx);
        animMtxList_setBoneMtx(bones, skeleton, piece->unk39, &mtx);
    }
    modelRender_setAnimMtxList(bones);
    for (i = 1; i <= mem->unk18[0]; i++) {
        modelRender_setAppendageVisibility(i, mem->unk18[i]);
    }
}

s32 chexploder_updatePieces(Actor *actor) {
    Struct_chexploder_mem *mem = actor_getAdditionalMem(actor, 0);
    Struct_chexploder_piece *piece = actor_getAdditionalMem(actor, 1);
    s32 i;
    s32 count = 0;
    f32 spB4[3];
    f32 dt;
    f32 length;
    s32 frame;
    f32 sp9C[3];
    f32 sp90[3];
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    s32 hit;

    dt = time_getDelta();
    frame = main_getFrameCountBits(1);
    mem->unk5C += dt;
    for (i = 0; i < mem->unkE; i++, piece++) {
        if (piece->unk34_14) {
            piece->unk24[0] += piece->unk30 * dt;
            piece->unk24[2] += piece->unk32 * dt;
            piece->unk18[1] += dt * piece->unk34_16;
            ml_getScaledVec3f(sp90, piece->unk18, dt * 2.0f);
            ml_getScaledVec3f(sp84, piece->unk18, dt);
            ml_getScaledVec3f(sp9C, piece->unkC, actor->scale);
            ml_vec3f_add(sp9C, piece->unk0);
            ml_vec3f_add(sp9C, actor->position);
            ml_vec3f_copy(sp78, sp9C);
            ml_vec3f_copy(sp6C, sp9C);
            ml_vec3f_add(sp6C, sp90);
            if (ml_vec3f_distance_sq(sp6C, actor->position) > 12250000.0f) {
                piece->unk34_14 = FALSE;
                continue;
            }
            if (!piece->unk34_15) {
                if (frame == (i & 1)) {
                    hit = mapModel_moveToCollision(sp78, sp6C, spB4, actor->unk14, mem->unkC);
                } else {
                    hit = FALSE;
                }
                if (hit) {
                    if (piece->unk34_13) {
                        length = ml_vec3f_magnitude(piece->unk18);
                        ml_vec3f_reflect(piece->unk18, piece->unk18, spB4);
                        ml_vec3f_set_length(piece->unk18, length * 0.35f);
                        piece->unk30 *= 0.35f;
                        piece->unk32 *= 0.35f;
                        piece->unk38++;
                        if (mem->unk10 < piece->unk38 || dt * length * 2.0f < 10.0f) {
                            piece->unk34_14 = FALSE;
                            continue;
                        }
                        chexploder_playImpactSound(actor, piece, sp6C);
                    }
                } else if (!piece->unk34_13) {
                    piece->unk34_13 = TRUE;
                }
            }
            ml_vec3f_add(piece->unk0, sp84);
            chexploder_spawnPieceParticles(actor, piece, sp6C);
            count++;
        }
    }
    return count;
}

void chexploder_playImpactSound(Actor *actor, Struct_chexploder_piece *piece, f32 *position) {
    Struct_chexploder_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 index;
    s32 id;
    s32 volume;
    f32 pitch;
    f32 step;

    if (mem->unk5C < 0.1f) {
        return;
    }
    if (mem->unk12 != 0 && mem->unk56 == 0) {
        index = mem->unk12 - 1;
        id = D_80801B28_chexploder[index].unk0;
        volume = D_80801B28_chexploder[index].unk2;
        pitch = rand_fBounded(D_80801B28_chexploder[index].unk4 / 256.0f, D_80801B28_chexploder[index].unk6 / 256.0f);
        step = D_80801B28_chexploder[index].unk8 / 256.0f;
        sfxsource_setSoundId(id);
        sfxsource_setSoundListPitch(pitch - ((u32)piece->unk38 - 1.0f) * step);
        sfxsource_setSoundListVolume(volume - (piece->unk38 - 1) * 4000);
        sfxsource_playPooled(7, actor->unk70_0, position, D_80801BA0_chexploder);
        if (mem->unk54 & 0x100) {
            mem->unk56 = TRUE;
        }
    }
    mem->unk5C = 0.0f;
}

void chexploder_spawnPieceParticles(Actor *actor, Struct_chexploder_piece *piece, f32 *position) {
    Struct_chexploder_mem *mem = actor_getAdditionalMem(actor, 0);

    if (piece->unk38 >= 3 || ml_vec3f_magnitude_sq(piece->unk18) < 90000.0f) {
        return;
    }
    switch (mem->unk13) {
        case 1: {
            s32 emitter = graphics_getWeatherEmitter(0x18);

            func_800BABB8(emitter, position, NULL, mem->unk58, D_80801BB0_chexploder);
            func_800BABB8(emitter, position, NULL, mem->unk58, D_80801BD8_chexploder);
            break;
        }
        case 2: {
            s32 emitter = graphics_getWeatherEmitter(0x18);

            func_800BABB8(emitter, position, NULL, mem->unk58, D_80801BB0_chexploder);
            func_800BABB8(emitter, position, NULL, mem->unk58, D_80801BE4_chexploder);
            break;
        }
        case 3: {
            s32 emitter = graphics_getWeatherEmitter(0x18);

            func_800BABB8(emitter, position, NULL, mem->unk58, D_80801BB0_chexploder);
            func_800BABB8(emitter, position, NULL, mem->unk58, D_80801BF0_chexploder);
            break;
        }
        case 4: {
            s32 emitter = graphics_getWeatherEmitter(0x18);

            func_800BABB8(emitter, position, NULL, mem->unk58, D_80801BB0_chexploder);
            func_800BABB8(emitter, position, NULL, mem->unk58, D_80801C00_chexploder);
            break;
        }
    }
}

void chexploder_initDefaults(Actor *actor) {
    Struct_chexploder_mem *mem = actor_getAdditionalMem(actor, 0);

    mem->unk0 = 800;
    mem->unk2 = 1000;
    mem->unk4 = 200;
    mem->unk6 = 300;
    mem->unk8 = -1050;
    mem->unkA = -950;
    mem->unkC = actor->scale * 30.0f;
    mem->unk10 = 4;
    mem->unk18[0] = 0;
    mem->unk12 = 0;
    mem->unk13 = 0;
    mem->unk58 = 1.0f;
    chexploder_setAppendageVisibility(actor, 1, 0);
    chexploder_setAppendageVisibility(actor, 2, 1);
}

void chexploder_initAnimatedPieces(Actor *actor, Actor *arg1, f32 *position, s32 flags) {
    Struct_chexploder_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 skeleton = (s32)modelbin_getSkeleton((ModelBin *)marker_loadModel(actor->marker));
    AnimCtrl *animCtrl = actor_getAnimCtrl(arg1);
    Struct_chexploder_piece *piece;
    s32 bones;
    s32 i;
    f32 sp6C[3];
    f32 sp60[3];

    anim_poseModelMatrices(actor->marker->unk10, skeleton, anctrl_getAnimation(animCtrl));
    mem->unkE = animMtxList_getSizeById(actor->marker->unk10);
    piece = (Struct_chexploder_piece *)actor_resizeAdditionalMem(actor, 1, mem->unkE * sizeof(Struct_chexploder_piece));
    bones = animMtxList_getFromId(actor->marker->unk10);
    for (i = 0; i < mem->unkE; i++, piece++) {
        piece->unk39 = _dbskeleton_getBoneId((SKELETON_STRUCT *)skeleton, i);
        ml_getRotation((f32 *)animMtxList_findBoneMtx(bones, skeleton, piece->unk39), piece->unk24);
    }
    piece = actor_getAdditionalMem(actor, 1);
    anim_buildModelMatrices(actor->marker->unk10, skeleton, anctrl_getAnimation(animCtrl));
    bones = animMtxList_getFromId(actor->marker->unk10);
    for (i = 0; i < mem->unkE; i++, piece++) {
        animMtxList_getBonePosition(bones, (void *)skeleton, piece->unk39, piece->unkC);
        ml_rotateOffsetByRotation(sp60, actor->rotation, piece->unkC[0], piece->unkC[1], piece->unkC[2]);
        ml_vec3f_apply_scale(sp60, actor->scale);
        ml_vec3f_add(sp60, actor->position);
        ml_getAnglesBetween(position, sp60, sp6C);
        ml_vec3f_clear(piece->unk0);
        ml_getOffsetFromRotation(piece->unk18, sp6C, 1000.0f);
        if (flags & 0x10) {
            piece->unk34_15 = TRUE;
        }
        switch (piece->unk39) {
            case 3:
                if (flags & 0x20) {
                    piece->unk34_14 = TRUE;
                } else {
                    piece->unk34_14 = FALSE;
                }
                break;
            default:
                piece->unk34_14 = TRUE;
                break;
        }
    }
    mem->unk5C = 1e10f;
    ml_vec3f_clear(actor->rotation);
    actor_getAdditionalMem(actor, 1);
}

void chexploder_initStaticPieces(Actor *actor, Actor *arg1, f32 *position, s32 flags) {
    Struct_chexploder_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 skeleton = (s32)modelbin_getSkeleton((ModelBin *)marker_loadModel(actor->marker));
    Struct_chexploder_piece *piece;
    s32 i;
    f32 sp6C[3];
    f32 sp60[3];

    mem->unkE = _dbskeleton_getBoneCount((SKELETON_STRUCT *)skeleton);
    piece = (Struct_chexploder_piece *)actor_resizeAdditionalMem(actor, 1, mem->unkE * sizeof(Struct_chexploder_piece));
    for (i = 0; i < mem->unkE; i++, piece++) {
        piece->unk39 = _dbskeleton_getBoneId((SKELETON_STRUCT *)skeleton, i);
        _dbskeleton_getBonePosition((SKELETON_STRUCT *)skeleton, piece->unk39, piece->unkC);
        ml_vec3f_clear(piece->unk0);
        ml_vec3f_sum(sp60, piece->unkC, actor->position);
        ml_getAnglesBetween(position, sp60, sp6C);
        ml_getOffsetFromRotation(piece->unk18, sp6C, 1000.0f);
        piece->unk24[0] = 0.0f;
        piece->unk24[1] = actor->rotation[1];
        piece->unk24[2] = 0.0f;
        if (flags & 0x10) {
            piece->unk34_15 = TRUE;
        }
        switch (piece->unk39) {
            case 3:
                if (flags & 0x20) {
                    piece->unk34_14 = TRUE;
                } else {
                    piece->unk34_14 = FALSE;
                }
                break;
            default:
                piece->unk34_14 = TRUE;
                break;
        }
    }
    mem->unk5C = 1e10f;
    ml_vec3f_clear(actor->rotation);
}

void chexploder_randomizePieceVelocity(Actor *actor, Actor *arg1) {
    Struct_chexploder_mem *mem = actor_getAdditionalMem(actor, 0);
    Struct_chexploder_piece *piece = actor_getAdditionalMem(actor, 1);
    s32 i;
    f32 length;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f26;

    for (i = 0; i < mem->unkE; i++, piece++) {
        if (piece->unk34_14) {
            length = rand_fBounded(mem->unk0, mem->unk2);
            temp_f22 = rand_fBounded(mem->unk8, mem->unkA);
            temp_f24 = rand_fBounded(mem->unk4, mem->unk6);
            temp_f26 = rand_fBounded(mem->unk4, mem->unk6);
            ml_vec3f_set_length(piece->unk18, length);
            ml_vec3f_set_length(piece->unk18, length);
            piece->unk34_16 = (s32)temp_f22;
            piece->unk30 = temp_f24;
            piece->unk32 = temp_f26;
        }
    }
}

void chexploder_applyImpactEffects(Actor *this, Actor *arg1, s32 arg2) {
    if (arg2 & 2) {
        func_800E1610(0, 30.0f, 0.9f, this->position);
    }
    if (arg2 & 1) {
        rumble_playEven(0, 3.0f, 0.25f);
    }
    if ((arg1 != NULL) && (arg2 & 8)) {
        actor_mark_delete(arg1);
    }
    if (arg2 & 0x40) {
        this->unk64_16 = 0;
    }
}

void chexploder_enableAnimatedVertexBuffers(Actor *actor, s32 arg1, Actor *arg2) {
    if (modelbin_getVertexAnimationList((ModelBin *)arg1) != NULL) {
        actor->unk70_24 = TRUE;
        actor->unk70_21 = FALSE;
    }
}

void chexploder_spawnFromActor(ActorMarker *marker, f32 x, f32 y, f32 z, s32 flags) {
    Struct_chexploder_mem *mem;
    Actor *sp30 = actorList_getFromMarker(marker);
    ActorMarker **unused = &marker;
    Actor *actor = actor_spawnChild(0x1FF, &sp30);

    mem = actor_getAdditionalMem(actor, 0);
    actor->actorDataf[0] = x;
    actor->actorDataf[1] = y;
    actor->actorDataf[2] = z;
    ml_vec3f_copy(actor->rotation, sp30->rotation);
    actor->scale = sp30->scale;
    if ((s16)actor->marker->unk10 == 0) {
        actor->marker->unk10 = animMtxList_newId();
    }
    mem->unk14 = sp30->marker->unk14;
    mem->unk16 = sp30->marker->unk16;
    mem->unk54 = flags;
    sp30->unk64_16 = FALSE;
    actor_copySpawnSettings(actor, sp30);
    chexploder_enableAnimatedVertexBuffers(actor, marker_loadModel(sp30->marker), sp30);
    actor->unk74_25 = FALSE;
    func_80103140(actor, mem->unk14, mem->unk16);
    chexploder_initDefaults(actor);
    if (actor_getAnimCtrl(sp30) != NULL) {
        chexploder_initAnimatedPieces(actor, sp30, actor->actorDataf, flags);
    } else {
        chexploder_initStaticPieces(actor, sp30, actor->actorDataf, flags);
    }
    event_setPointerArg(actor->marker);
    event_sendToActor(sp30, 0x90, mem->unk14);
    chexploder_randomizePieceVelocity(actor, sp30);
    chexploder_applyImpactEffects(actor, sp30, flags);
}

void chexploder_spawnActor(ActorMarker *marker, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 flags) {
    f32 position[3];
    Actor *actor;
    Actor *other = (Actor *)marker;
    ActorMarker **unused = &marker;
    f32 yaw;
    s32 modelId;
    f32 scale;
    Struct_chexploder_mem *mem;

    modelId = ((Struct_chexploder_arg2 *)&arg1)->unk0;
    position[0] = ((Struct_chexploder_arg2 *)&arg1)->unk2;
    position[1] = ((Struct_chexploder_arg2 *)&arg2)->unk0;
    position[2] = ((Struct_chexploder_arg2 *)&arg2)->unk2;
    yaw = *(f32 *)&arg3;
    scale = *(f32 *)&arg4;
    actor = actor_spawnWithYaw_f32(0x1FF, position, yaw);
    mem = actor_getAdditionalMem(actor, 0);
    if (other != NULL) {
        other = actorList_getFromMarker((ActorMarker *)other);
    } else {
        other = NULL;
    }
    actor->scale = scale;
    ml_vec3f_copy(actor->actorDataf, actor->position);
    if (other != NULL) {
        event_setPointerArg(actor->marker);
        if (event_sendToActor(other, 0x8D, modelId) > 0) {
            event_getVector(actor->actorDataf);
        }
    }
    mem->unk14 = modelId;
    mem->unk16 = 0;
    mem->unk54 = flags;
    if (other != NULL) {
        actor_copySpawnSettings(actor, other);
        actor->unk74_25 = FALSE;
    }
    func_80103140(actor, mem->unk14, mem->unk16);
    chexploder_enableAnimatedVertexBuffers(actor, marker_loadModel(actor->marker), other);
    chexploder_initDefaults(actor);
    if (other != NULL && (flags & 0x80) && actor_getAnimCtrl(other) != NULL) {
        chexploder_initAnimatedPieces(actor, other, actor->actorDataf, flags);
    } else {
        chexploder_initStaticPieces(actor, NULL, actor->actorDataf, flags);
    }
    if (other != NULL) {
        event_setPointerArg(actor->marker);
        event_sendToActor(other, 0x90, mem->unk14);
    }
    chexploder_randomizePieceVelocity(actor, other);
    chexploder_applyImpactEffects(actor, other, flags);
}

void chexploder_queueAtPosition(Actor *actor, f32 *position, s32 flags) {
    f32 sp24[3];

    if (position != NULL) {
        ml_vec3f_copy(sp24, position);
    } else {
        actor_getCenterPosition(actor, sp24);
    }
    if (flags & 4) {
        actor_disableCollision(actor);
    }
    _chbaddiesetup_addCallbackWithFiveArgs((s32)_chexploder_spawnFromActor, (s32)actor->marker, *(s32 *)&sp24[0], *(s32 *)&sp24[1], *(s32 *)&sp24[2], flags);
}

void chexploder_queueAtMarkerPosition(Actor *arg0, s16 *arg1, s32 arg2) {
    f32 sp1C[3];

    ml_vec3s_to_vec3f(sp1C, arg1);
    chexploder_queueAtPosition(arg0, sp1C, arg2);
}

void chexploder_queueModelAtPosition(Actor *actor, s32 modelId, f32 *position, f32 yaw, f32 scale, s32 flags) {
    Struct_chexploder_arg2 sp34;
    Struct_chexploder_arg2 sp30;
    ActorMarker *marker;

    if (actor != NULL) {
        marker = actor->marker;
    } else {
        marker = NULL;
    }
    sp34.unk0 = modelId;
    sp34.unk2 = position[0];
    sp30.unk0 = position[1];
    sp30.unk2 = position[2];
    if (flags & 4) {
        actor_disableCollision(actor);
    }
    _chbaddiesetup_addCallbackWithSixArgs((s32 *)_chexploder_spawnActor, *(s32 *)&marker, *(s32 *)&sp34, *(s32 *)&sp30, *(s32 *)&yaw, *(u32 *)&scale, (ActorMarker *)flags);
}

void chexploder_setVelocityRange(Actor *arg0, f32 arg1, f32 arg2) {
    Struct_chexploder_mem *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    temp_v0->unk0 = arg1;
    temp_v0->unk2 = arg2;
}

void chexploder_setVerticalVelocityRange(Actor *arg0, f32 arg1, f32 arg2) {
    Struct_chexploder_mem *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    temp_v0->unk8 = arg1;
    temp_v0->unkA = arg2;
}

void chexploder_setBounceRange(Actor *arg0, f32 arg1, f32 arg2) {
    Struct_chexploder_mem *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    temp_v0->unk4 = arg1;
    temp_v0->unk6 = arg2;
}

void chexploder_setAppendageVisibility(Actor *actor, s32 index, s32 value) {
    Struct_chexploder_mem *mem = actor_getAdditionalMem(actor, 0);

    mem->unk18[index] = value;
    if (mem->unk18[0] < index) {
        mem->unk18[0] = index;
    }
}

void chexploder_setActivePieces(Actor *actor, s16 *list) {
    Struct_chexploder_mem *mem = actor_getAdditionalMem(actor, 0);
    Struct_chexploder_piece *piece = actor_getAdditionalMem(actor, 1);
    s32 i;
    s32 j;
    s32 found;

    for (i = 0; i < mem->unkE; i++, piece++) {
        found = FALSE;
        for (j = 0; list[j] != -1; j++) {
            if (piece->unk39 == list[j]) {
                found = TRUE;
                break;
            }
        }
        piece->unk34_14 = found;
    }
}

void chexploder_hidePieces(Actor *actor, s16 *list) {
    Struct_chexploder_mem *mem = actor_getAdditionalMem(actor, 0);
    Struct_chexploder_piece *piece = actor_getAdditionalMem(actor, 1);
    s32 i;
    s32 j;

    for (i = 0; i < mem->unkE; i++, piece++) {
        for (j = 0; list[j] != -1; j++) {
            if (piece->unk39 == list[j]) {
                piece->unk34_14 = FALSE;
                break;
            }
        }
    }
}

void chexploder_setScaledCollisionRadius(Actor *arg0, s32 arg1) {
    ((Struct_chexploder_mem *)actor_getAdditionalMem(arg0, 0))->unkC = arg0->scale * arg1;
}

void chexploder_setImpactSoundPreset(Actor *arg0, s32 arg1) {
    ((Struct_chexploder_mem *)actor_getAdditionalMem(arg0, 0))->unk12 = arg1;
}

void chexploder_setMaxBounces(Actor *arg0, s32 arg1) {
    ((Struct_chexploder_mem *)actor_getAdditionalMem(arg0, 0))->unk10 = arg1;
}

void chexploder_setParticleEffect(Actor *arg0, s32 arg1, f32 arg2) {
    Struct_chexploder_mem *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    temp_v0->unk13 = arg1;
    temp_v0->unk58 = arg2;
}

void chexploder_setModel(Actor *actor, s32 arg1) {
    Struct_chexploder_mem *mem = actor_getAdditionalMem(actor, 0);

    mem->unk14 = arg1;
    func_80103140(actor, mem->unk14, mem->unk16);
}

