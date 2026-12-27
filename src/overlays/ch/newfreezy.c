#include "ch/new/freezy.h"

typedef enum {
    ICE_BLOCK_FORMING = 1, // grows from its neighbour to its own bone
    ICE_BLOCK_FROZEN,      // full size, twinkles
    ICE_BLOCK_UNUSED,      // no block on this bone
    ICE_BLOCK_FALLING,     // the ice broke, bounces around
    ICE_BLOCK_RESTING      // came to rest
} IceBlockState;

// One block of ice per bone of the frozen character
typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 rotation[3];
    /* 0x18 */ f32 velocity[3];
    /* 0x24 */ f32 startPosition[3];
    /* 0x30 */ f32 spin[3];
    /* 0x3C */ f32 drawPosition[3];
    /* 0x48 */ f32 size;
    /* 0x4C */ f32 drawScale;
    /* 0x50 */ f32 progress;
    /* 0x54 */ f32 startDistance; // the ice spreads from bone to bone, this is when the block starts to grow
    /* 0x58 */ f32 endDistance;
    /* 0x5C */ s8 state;
    /* 0x5D */ s8 modelIndex;
    /* 0x5E */ s8 targetBone; // bone to point at, or -5 to -2 for a fixed offset
    /* 0x5F */ u8 pad5F;
} IceBlock;

// Which bones get a block, sent by the frozen character
typedef struct {
    /* 0x0 */ s32 bone;
    /* 0x4 */ f32 scale;
    /* 0x8 */ s8 modelIndex;
    /* 0x9 */ s8 targetBone;
    /* 0xA */ u8 padA[2];
} IceBlockInfo;

typedef struct {
    u8 pad0[0xE];
    s16 parent;
} Bone_chnewfreezy;

typedef struct {
    u8 pad0[8];
    Bone_chnewfreezy bones[1];
} Skeleton_chnewfreezy;

typedef struct {
    f32 unk0[3];
} Vec3f_chnewfreezy;

typedef struct {
    f32 unk0[4];
} Quat_chnewfreezy;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i_chnewfreezy;

typedef struct {
    s16 unk0;
    s16 unk2;
} EventArg_chnewfreezy;

void animMtxList_freeById(s16);
void animMtxList_poseScaledById(s16, void *, s32);
void ml_quat_fromEulerYXZ(f32 *, f32 *);
void ml_quat_multiply(f32 *, f32 *, f32 *);
void boneTransformList_getRotation(s32, s32, f32 *);
void boneTransformList_setRotation(s32, s32, f32 *);
s32 _dbskeleton_getBoneCount(void *);
s32 _subaddielink_findMarker(void *);
void _sufreezy_playSound(Actor *);
void _sufreezy_spawnImpact(ActorMarker *, s32);
void _sufreezy_disableCollision(ActorMarker *, s32);
void _sufreezy_setImpactDelay(ActorMarker *, s32);
void _sufreezy_hitLinkedActor(ActorMarker *, s32);
void chnewfreezy_linkIceBlocks(Actor *actor, void *arg1, s32 count, s32 index);

void chnewfreezy_update(Actor *actor);
void chnewfreezy_draw(Actor *this, Gfx **gfx);
void chnewfreezy_free(Actor *actor);
void chnewfreezy_init();
s32 chnewfreezy_eventHandler(Actor *this, s32 event, EventArg_chnewfreezy arg2);

Vec3f_chnewfreezy D_80801950_chnewfreezy = { { 0.577f, 0.577f, 0.577f } };
Quat_chnewfreezy D_8080195C_chnewfreezy = { { 0.0f, 0.0f, 0.0f, 0.0f } };
Vec3f_chnewfreezy D_8080196C_chnewfreezy = { { 0.0f, 0.0f, 0.0f } };

ActorData D_80801978_chnewfreezy = {
    /*0x0*/ 0x2F6,
    /*0x2*/ 0x2FF,
    /*0x4*/ 0x75D,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chnewfreezy_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chnewfreezy_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x12,
    /*0x26*/ 0x20,
    /*0x28*/ chnewfreezy_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0x8,
    /*0x34*/ chnewfreezy_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2000,
    /*0x40*/ chnewfreezy_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chnewfreezy_init()
{
    _sufreezy_init();
}

void chnewfreezy_free(Actor *actor) {
    if ((s16)actor->marker->unk10) {
        animMtxList_freeById(actor->marker->unk10);
        actor->marker->unk10 = 0;
    }
}

void chnewfreezy_updateLinkedActor(Actor *actor) {
    actor_setDrawListMask(_subaddielink_getActor(actor_getAdditionalMem(actor, 1)), actor->unk79_4);
}

void chnewfreezy_resetLinkedActor(Actor *actor)
{
    _sufreezy_resetLinkedActor();
    actor_disableCollision(actor);
}
// Breaks the ice: every block flies away from the camera
void chnewfreezy_startIceFall(Actor *actor) {
    IceBlock *part;
    u32 i;
    f32 position[3];
    f32 pitch;
    f32 yaw;
    f32 angle;
    s32 pad[2];

    part = (IceBlock *)actor_getAdditionalMem(actor, 0);
    if (!actor->unk64_20) {
        actor->unk64_20 = TRUE;
        actor->unk54 = 0.0f;
        player_getCachedCoords(position);
        for (i = 0; i < actor->unk6C_0; i++) {
            if (part->state == ICE_BLOCK_UNUSED) {
                part++;
                continue;
            }
            pitch = 20.0f;
            yaw = 65.0f;
            angle = ml_getYawBetween(part->position, position);
            ml_getOffsetFromPitchYaw(part->velocity, rand_fBounded(-pitch, pitch) + 130.0f, rand_fBounded(-yaw, yaw) + angle, rand_fBounded(800.0f, 1000.0f));
            part->spin[0] = rand_fBounded(-25.0f, 25.0f);
            part->spin[1] = rand_fBounded(-25.0f, 25.0f);
            part->spin[2] = rand_fBounded(-25.0f, 25.0f);
            part->state = ICE_BLOCK_FALLING;
            part->drawScale *= 0.6f;
            part++;
        }
        _sufreezy_spawnImpact(actor->marker, 8);
    }
}

void chnewfreezy_update(Actor *actor) {
    IceBlock *part;
    u32 i;
    s32 twinkle;
    s32 active;
    Actor *link;
    f32 effect[3];
    f32 camera[3];
    f32 angle[2];
    s32 j;
    f32 offset[3];
    f32 step[3];
    f32 from[3];
    f32 to[3];
    f32 normal[3];
    f32 speed;
    f32 distance;
    f32 reach;
    s32 pad;

    part = (IceBlock *)actor_getAdditionalMem(actor, 0);
    active = actor->unk6C_0;
    if (actor->unk64_20) {
        if (actor->unk54 < 5.0f) {
            actor->unk54 += time_getDelta();
        } else {
            _subaddiefade_startFadeOut(actor);
        }
    }
    link = (Actor *)_subaddielink_getActor(actor_getAdditionalMem(actor, 1));
    if (link) {
        if (!link->unk7A_2) {
            chnewfreezy_updateLinkedActor(actor);
            chnewfreezy_resetLinkedActor(actor);
        } else {
            _sudeflect_updateSphereCollisions(actor->position, 0.0f, actor->unk74_7 * 0.75f, 2);
            if (timer_reachedZero(&actor->unk58)) {
                chnewfreezy_updateLinkedActor(actor);
                chnewfreezy_startIceFall(actor);
                chnewfreezy_resetLinkedActor(actor);
            }
        }
    }
    twinkle = rand_iBounded(0, actor->unk6C_0 * 5);
    for (i = 0; i < actor->unk6C_0; i++, part++) {
        switch (part->state) {
            case ICE_BLOCK_FROZEN:
                if ((s32)i == twinkle) {
                    camera_getCoords(camera);
                    ml_getAnglesBetween(part->position, camera, angle);
                    for (j = 0; j < 2; j++) {
                        angle[1] += rand_fBounded(0.0f, 160.0f) - 80.0f;
                    }
                    ml_getOffsetFromRotation(effect, angle, part->drawScale * 25.0f);
                    do {
                        ml_vec3f_add(effect, part->position);
                        _fxtwinkle_spawn(effect, 0x9E5);
                    } while (0);
                }
                break;
            case ICE_BLOCK_FORMING:
                part->progress = ml_map_f(actor->actorDataf[3], part->startDistance, part->endDistance, 0, 1);
                if (part->progress >= 1.0f) {
                    part->state = ICE_BLOCK_FROZEN;
                }
                part->drawScale = part->size * part->progress;
                ml_getdiff_vec3f(offset, part->position, part->startPosition);
                ml_vec3f_apply_scale(offset, part->progress);
                ml_vec3f_sum(part->drawPosition, part->startPosition, offset);
                break;
            case ICE_BLOCK_FALLING:
                ml_getScaledVec3f(step, part->velocity, time_getDelta());
                ml_vec3f_copy(from, part->drawPosition);
                ml_vec3f_sum(to, from, step);
                ml_vec3f_add(to, step);
                if (mapModel_checkFloorCollision(from, to, normal, 0x20020)) {
                    speed = ml_vec3f_magnitude(part->velocity);
                    reach = 2 * ml_vec3f_magnitude(step);
                    distance = ml_vec3f_distance(from, to);
                    if (distance < reach) {
                        ml_vec3f_apply_scale(step, distance / reach * 0.9f);
                    }
                    ml_vec3f_reflect(part->velocity, part->velocity, normal);
                    ml_vec3f_set_length(part->velocity, speed * 0.35f);
                    ml_vec3f_apply_scale(part->spin, 0.350f);
                    if (speed < 250.0f) {
                        part->state = ICE_BLOCK_RESTING;
                    }
                } else {
                    part->velocity[0] *= 0.95f;
                    part->velocity[2] *= 0.95f;
                    part->velocity[1] -= 50.0f;
                    ml_vec3f_add(part->rotation, part->spin);
                    ml_vec3f_apply_scale(part->spin, 0.99f);
                }
                ml_vec3f_add(part->drawPosition, step);
                break;
            case ICE_BLOCK_UNUSED:
                active--;
                break;
            case ICE_BLOCK_RESTING:
                active--;
                break;
        }
    }
    if (active == 0) {
        _subaddiefade_startFadeOut(actor);
    } else {
        actor->actorDataf[3] += time_getDelta() * 450.0f * actor->actorDataf[7];
    }
    actor->unk50 += time_getDelta();
}

// Spreads the ice from one bone to its parent and children
void chnewfreezy_linkIceBlocks(Actor *actor, void *arg1, s32 count, s32 index) {
    IceBlock *part;
    Bone_chnewfreezy *bones;
    s32 i;
    Bone_chnewfreezy *self;
    Bone_chnewfreezy *other;
    IceBlock *block;
    IceBlock *source;

    part = (IceBlock *)actor_getAdditionalMem(actor, 0);
    bones = ((Skeleton_chnewfreezy *)arg1)->bones;
    for (i = 0; i < count; i++) {
        self = &bones[index];
        other = &bones[i];
        block = &part[i];
        if (other == self) { continue; }
        if (block->endDistance == -1.0f && (index == other->parent || i == self->parent)) {
            source = &part[index];
            block->startDistance = source->endDistance;
            block->endDistance = ml_vec3f_distance(block->position, source->position) + source->endDistance;
            ml_vec3f_copy(block->startPosition, source->position);
            chnewfreezy_linkIceBlocks(actor, arg1, count, i);
            if (block) {}
        }
    }
}

void chnewfreezy_updateBlockRotations(Actor *this, void *skeleton) {
    IceBlock *part;
    s32 model;
    u32 i;
    s32 pad;
    MtxF mtx;

    part = (IceBlock *)actor_getAdditionalMem(this, 0);
    animMtxList_poseById(this->marker->unk10, (s32)skeleton, modelRender_getCurrentAnimation());
    model = animMtxList_getFromId(this->marker->unk10);
    for (i = 0; i < this->unk6C_0; i++) {
        mlMtxSet(animMtxList_findBoneMtx(model, skeleton, _dbskeleton_getBoneId(skeleton, i)));
        mlMtxRotatePYR(this->rotation[0], this->rotation[1], this->rotation[2]);
        mlMtxGet(&mtx);
        ml_getRotation(&mtx, part->rotation);
        part->rotation[1] -= 90.0f;
        part->rotation[2] = -part->rotation[0];
        part->rotation[0] = 0.0f;
        part++;
    }
}

void chnewfreezy_updateBlockSizes(Actor *actor, void *skeleton) {
    IceBlock *part;
    s32 model;
    u32 i;
    s32 bone;
    MtxF mtx;
    Vec3f_chnewfreezy offset;
    f32 vec[3];

    part = (IceBlock *)actor_getAdditionalMem(actor, 0);
    animMtxList_poseScaledById(actor->marker->unk10, skeleton, modelRender_getCurrentAnimation());
    model = animMtxList_getFromId(actor->marker->unk10);
    for (i = 0; i < actor->unk6C_0; i++) {
        bone = _dbskeleton_getBoneId(skeleton, i);
        offset = D_80801950_chnewfreezy;
        mlMtxSet(animMtxList_findBoneMtx(model, skeleton, bone));
        mlMtxGet(&mtx);
        ml_transformPoint(&mtx, vec, offset.unk0);
        part->size = sqrtf(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]);
        part++;
    }
}

void chnewfreezy_updateBlockPositions(Actor *this, void *skeleton) {
    IceBlock *part;
    s32 model;
    u32 i;

    part = (IceBlock *)actor_getAdditionalMem(this, 0);
    animMtxList_buildById(this->marker->unk10, (s32)skeleton, modelRender_getCurrentAnimation());
    model = animMtxList_getFromId(this->marker->unk10);
    for (i = 0; i < this->unk6C_0; i++) {
        animMtxList_getBonePosition(model, skeleton, _dbskeleton_getBoneId(skeleton, i), part->position);
        ml_vec3f_apply_scale(part->position, this->actorDataf[7]);
        ml_rotateOffsetByRotation(part->position, this->rotation, part->position[0], part->position[1], part->position[2]);
        ml_vec3f_add(part->position, this->position);
        part->drawScale = 0.0f;
        ml_vec3f_copy(part->startPosition, part->position);
        part++;
    }
}

void chnewfreezy_findNearestIceBlock(Actor *actor, void *skeleton) {
    IceBlock *part;
    s32 nearest;
    f32 max;
    f32 min;
    f32 dist;
    u32 i;

    part = (IceBlock *)actor_getAdditionalMem(actor, 0);
    nearest = -1;
    max = 0.0f;
    min = 0.0f;
    for (i = 0; i < actor->unk6C_0; i++) {
        dist = ml_vec3f_distance(&actor->actorDataf[0], part->position);
        if (i == 0 || max < dist) {
            max = dist;
        }
        if (i == 0 || dist < min) {
            min = dist;
            nearest = i;
        }
        part->endDistance = -1.0f;
        part++;
    }
    if (nearest != -1) {
        part = (IceBlock *)actor_getAdditionalMem(actor, 0) + nearest;
        part->endDistance = 100.0f;
        part->startDistance = 0.0f;
        chnewfreezy_linkIceBlocks(actor, skeleton, actor->unk6C_0, nearest);
    }
}

// Gives the bones listed in info their size, model and rotation, the others get no block
void chnewfreezy_configureIceBlocks(Actor *actor, void *skeleton, IceBlockInfo *info, s32 infoCount) {
    IceBlock *part;
    s32 pad;
    u32 i;
    s32 j;
    u32 k;
    s32 bone;

    part = (IceBlock *)actor_getAdditionalMem(actor, 0);
    for (i = 0; i < actor->unk6C_0; i++) {
        bone = _dbskeleton_getBoneId(skeleton, i);
        part->state = ICE_BLOCK_UNUSED;
        if (part->endDistance == -1.0f) {
            part->endDistance = 100.0f;
        }
        for (j = 0; j < infoCount; j++) {
            if (info[j].bone == bone) {
                part->size *= info[j].scale;
                part->state = ICE_BLOCK_FORMING;
                part->modelIndex = info[j].modelIndex;
                part->targetBone = info[j].targetBone;
                if (part->targetBone >= 0) {
                    for (k = 0; k < actor->unk6C_0; k++) {
                        if (_dbskeleton_getBoneId(skeleton, k) == part->targetBone) {
                            ml_getAnglesBetween(part->position, ((IceBlock *)actor_getAdditionalMem(actor, 0))[k].position, part->rotation);
                            part->rotation[2] = part->rotation[0];
                            part->rotation[1] -= 90.0f;
                            part->rotation[0] = 0.0f;
                        }
                    }
                } else {
                    switch (part->targetBone) {
                        case -4:
                            ml_translateAngleDist_3D(part->position, part->rotation[0] + 45.0f, actor->rotation[1], part->size * 25.0f);
                            break;
                        case -5:
                            ml_translateAngleDist_3D(part->position, part->rotation[0] + 45.0f, part->rotation[1] + 90.0f, part->size * 25.0f);
                            break;
                        case -3:
                            ml_translateAngleDist_3D(part->position, part->rotation[0] + 90.0f, part->rotation[1] + 90.0f, part->size * 25.0f);
                            break;
                        case -2:
                            ml_translateAngleDist_3D(part->position, part->rotation[0] - 90.0f, part->rotation[1] + 90.0f, part->size * 25.0f);
                            break;
                    }
                }
            }
        }
        part->size *= actor->actorDataf[7];
        part++;
    }
}

void chnewfreezy_updateLookRotation(f32 arg0, f32 arg1) {
    Quat_chnewfreezy sp58 = D_8080195C_chnewfreezy;
    Vec3f_chnewfreezy sp4C = D_8080196C_chnewfreezy;
    f32 sp3C[4];
    f32 sp2C[4];
    s32 sp28;

    sp28 = modelRender_getCurrentAnimation();
    boneTransformList_getRotation(sp28, 0x12, sp3C);
    sp4C.unk0[1] = arg0 * 0.75f;
    sp4C.unk0[0] = -arg1 * 0.9f;
    ml_quat_fromEulerYXZ(sp58.unk0, sp4C.unk0);
    ml_quat_multiply(sp58.unk0, sp58.unk0, sp3C);
    boneTransformList_setRotation(sp28, 0x12, sp58.unk0);
    boneTransformList_getRotation(sp28, 1, sp2C);
    sp4C.unk0[1] = arg0 * 0.25f;
    sp4C.unk0[0] = -arg1 * 0.1f;
    ml_quat_fromEulerYXZ(sp58.unk0, sp4C.unk0);
    ml_quat_multiply(sp58.unk0, sp58.unk0, sp2C);
    boneTransformList_setRotation(sp28, 1, sp58.unk0);
}

f32 chnewfreezy_getIceBlockRange(Actor *this) {
    IceBlock *part;
    f32 dist;
    f32 max;
    u32 i;

    part = (IceBlock *)actor_getAdditionalMem(this, 0);
    max = 0.0f;
    for (i = 0; i < this->unk6C_0; i++) {
        if (part->state != ICE_BLOCK_UNUSED) {
            dist = ml_vec3f_distance(&this->actorDataf[4], part->position) + 25.0f * part->size;
            if (max < dist) {
                max = dist;
            }
        }
        part++;
    }
    return max;
}

// Freezes the character of this marker, position is where it was hit. Returns NULL if it can't be frozen
Actor *chnewfreezy_spawnIceShell(ActorMarker *marker, Vec3i_chnewfreezy position) {
    Actor *target;
    Actor *actor;
    void *skeleton;
    IceBlockInfo *info;
    s32 infoCount;
    s32 hasLook;
    f32 lookX;
    f32 lookY;
    f32 look[3];

    hasLook = FALSE;
    target = actorList_getFromMarker(marker);
    infoCount = event_sendToActor(target, 0x38, 0);
    if (infoCount <= 0) {
        return NULL;
    }
    info = event_getPointerArg();
    actor = actor_spawnChild(0x2FF, &target);
    actor->actorDataf[0] = position.x;
    actor->actorDataf[1] = position.y;
    actor->actorDataf[2] = position.z;
    actor->rotation[0] = target->rotation[0];
    actor->rotation[1] = target->rotation[1];
    actor->rotation[2] = target->rotation[2];
    actor->actorDataf[7] = target->scale;
    actor->unk50 = 0.0f;
    actor_getCenterPosition(target, &actor->actorDataf[4]);
    skeleton = modelbin_getSkeleton((ModelBin *)marker_loadModel(target->marker));
    actor->unk6C_0 = _dbskeleton_getBoneCount(skeleton);
    actor_resizeAdditionalMem(actor, 0, actor->unk6C_0 * sizeof(IceBlock));
    if (!(s16)actor->marker->unk10) {
        actor->marker->unk10 = animMtxList_newId();
    }
    func_800DF41C(func_8008B4D4(actor_getAnimCtrl(target)));
    if (event_sendToActor(target, 0x94, 0) > 0) {
        event_getVector(look);
        hasLook = TRUE;
        lookX = look[0];
        lookY = look[1];
    }
    if (hasLook) {
        chnewfreezy_updateLookRotation(lookY, lookX);
    }
    chnewfreezy_updateBlockRotations(actor, skeleton);
    chnewfreezy_updateBlockSizes(actor, skeleton);
    chnewfreezy_updateBlockPositions(actor, skeleton);
    chnewfreezy_findNearestIceBlock(actor, skeleton);
    chnewfreezy_configureIceBlocks(actor, skeleton, info, infoCount);
    actor->unk74_7 = chnewfreezy_getIceBlockRange(actor);
    actor->scale = actor->unk74_7 / actorMarker_getCollisionRadius(actor->marker);
    _sufreezy_playSound(actor);
    return actor;
}

void chnewfreezy_draw(Actor *this, Gfx **gfx) {
    IceBlock *part;
    s32 models[3];
    u32 i;

    if (coords_isSphereVisible((s32)&this->actorDataf[4], this->unk74_7)) {
        part = (IceBlock *)actor_getAdditionalMem(this, 0);
        models[0] = (s32)asset_load(0x74C);
        models[1] = (s32)asset_load(0x74D);
        models[2] = (s32)asset_load(0x74E);
        for (i = 0; i < this->unk6C_0; i++) {
            if (part->state != ICE_BLOCK_UNUSED) {
                if (_subaddiefade_getAlpha(this) < 0xFF) {
                    modelRender_setEnvAlpha(_subaddiefade_getAlpha(this));
                }
                func_800DF830(2);
                modelRender_drawModel(part->drawPosition, part->rotation, part->drawScale, NULL, models[part->modelIndex]);
            }
            part++;
        }
    }
}

s32 chnewfreezy_eventHandler(Actor *this, s32 event, EventArg_chnewfreezy arg2) {
    switch (event) {
        case 0x3E:
            if (0.75f < this->unk50) {
                chnewfreezy_updateLinkedActor(this);
                _sufreezy_disableCollision(this->marker, *(s32 *)&arg2);
                chnewfreezy_startIceFall(this);
                chnewfreezy_resetLinkedActor(this);
            }
            break;
        case 0x3F:
            _sufreezy_setImpactDelay(this->marker, *(s32 *)&arg2);
            break;
        case 0x40:
            chnewfreezy_updateLinkedActor(this);
            _sufreezy_hitLinkedActor(this->marker, *(s32 *)&arg2);
            chnewfreezy_startIceFall(this);
            chnewfreezy_resetLinkedActor(this);
            break;
        case 0x95:
            if (!_subaddielink_findMarker(actor_getAdditionalMem(this, 1))) {
                actor_mark_delete(this);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chnewfreezy_getActorData()
{
    return &D_80801978_chnewfreezy;
}
