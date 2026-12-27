#include "common.h"

typedef struct {
    u32 pad0_19 : 13;
    u32 unk0_16 : 3;
    u32 unk0_13 : 3;
    u32 unk0_10 : 3;
    u32 scale : 8;
    u32 isMirrored : 1;
    u32 pad0_0 : 1;
    s16 position[3];
    u16 frame : 5;
    u16 unkA_6 : 5;
    u16 padA_0 : 6;
} Struct_gspropprop_sprite;
typedef struct {
    u16 unk0;
    u8 yaw;
    u8 roll;
    s16 position[3];
    u8 scale;
    u8 padB;
} Struct_gspropprop_model;
typedef struct {
    ActorMarker *marker;
    s32 unk4;
    u32 pad8_6 : 26;
    u32 isMirrored : 1;
    u32 pad8_2 : 3;
    u32 isModel : 1;
    u32 isActor : 1;
} Struct_gspropprop_actor;
typedef union {
    Struct_gspropprop_sprite sprite;
    Struct_gspropprop_model model;
    Struct_gspropprop_actor actor;
} Struct_gspropprop_prop;
typedef struct {
    s16 frameCount;
    s16 unk2;
    u8 pad4[0xC];
    u32 frameTime : 4;
    u32 playMode : 3;
    u32 unk10_23 : 2;
    u32 unk10_21 : 2;
    u32 pad10_0 : 21;
} Struct_gspropprop_image;
typedef struct {
    u16 unk0;
    u16 pad2_2 : 14;
    u16 isMirrored : 1;
    u16 pad2_0 : 1;
    s16 position[3];
    u16 frame : 5;
    u16 unkA_6 : 5;
    u16 padA_1 : 5;
    u16 isActor : 1;
} Struct_gspropprop_frame;


Struct_gspropprop_image *actorMarker_getImage(ActorMarker *);
Struct_gspropprop_image *gspropprop_loadSprite(s32);
s32 gspropprop_loadModel(s32);
f32 vtxList_getRadius(s32);
s32 modelbin_getVtxList(s32);
s16 _gsproplookup_getModelId(Struct_gspropprop_prop *);
s32 _gsproplookup_getSpriteId(void *);
s32 image_getDuration(Struct_gspropprop_image *);
void gspropprop_drawModel(GraphicsBuffers *, f32 *, f32 *, f32, s32);
void gspropprop_drawSprite(GraphicsBuffers *, f32 *, f32, s32, s32, s32, s32, s32, s32);
s32 func_8001211C(void);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);

f32 gspropprop_getSpriteDuration(Struct_gspropprop_prop *prop);
f32 gspropprop_getModelRadius(Struct_gspropprop_prop *prop);

void gspropprop_getPosition(s16 *arg0, s32 *arg1) {
    arg1[0] = arg0[2];
    arg1[1] = arg0[3];
    arg1[2] = arg0[4];
}

f32 gspropprop_getSpriteDuration(Struct_gspropprop_prop *prop) {
    return (f32) image_getDuration(gspropprop_loadSprite(_gsproplookup_getSpriteId(prop)));
}

f32 gspropprop_getModelRadius(Struct_gspropprop_prop *prop) {
    return vtxList_getRadius(modelbin_getVtxList(gspropprop_loadModel(_gsproplookup_getModelId(prop))));
}

f32 gspropprop_getRadius(Struct_gspropprop_prop *prop) {
    if (prop->actor.isModel) {
        return gspropprop_getModelRadius(prop) * 0.5f * prop->model.scale * 0.01f;
    }
    return gspropprop_getSpriteDuration(prop) * 0.5f * prop->sprite.scale * 0.01f;
}

void gspropprop_updateFrame(Struct_gspropprop_frame *prop) {
    Struct_gspropprop_image *image;
    s32 frameTime;
    s32 playMode;
    s32 flipX;
    s32 flipY;
    s32 frameCount;
    s32 isPingPong;
    s32 cycle;
    s32 offset;
    s32 isBackwards;
    s32 frame;

    if (prop->isActor) {
        image = actorMarker_getImage(((Struct_gspropprop_actor *)prop)->marker);
    } else {
        image = gspropprop_loadSprite(_gsproplookup_getSpriteId(prop));
    }
    if (image != NULL && image->playMode) {
        frameTime = image->frameTime;
        playMode = image->playMode;
        flipX = image->unk10_23;
        flipY = image->unk10_21;
        frameCount = image->frameCount;
        isPingPong = playMode == 1 || playMode == 2;
        cycle = playMode == 3 ? frameCount : (frameCount - isPingPong) * 2;
        offset = prop->unkA_6 * cycle / 32;
        frame = (func_8001211C() % (cycle * frameTime) / frameTime + offset) % cycle;
        isBackwards = 0;
        switch (flipX) {
            default:
                flipX = 0;
                break;
            case 1:
                flipX = (prop->unkA_6 & 2) ? 1 : 0;
                break;
            case 2:
                flipX = 1;
                break;
            case 3:
                flipX = prop->isMirrored;
                break;
        }
        switch (playMode) {
            case 4:
                isBackwards = frame >= frameCount;
            case 1:
                flipY = frame >= frameCount;
                break;
            case 2:
                isBackwards = frame >= frameCount;
            default:
                switch (flipY) {
                    case 1:
                        flipY = (prop->unkA_6 & 1) ? 1 : 0;
                        break;
                    case 2:
                        flipY = 1;
                        break;
                    default:
                        if (prop->isActor) {
                            flipY = ((Struct_gspropprop_actor *)prop)->isMirrored;
                        } else {
                            flipY = prop->isMirrored;
                        }
                        break;
                }
                break;
        }
        frame = (flipY ^ flipX ^ isBackwards) ? cycle - frame : frame;
        frame += isPingPong ? flipX : -flipX;
        if (frame < 0) {
            frame += frameCount;
        } else {
            frame %= frameCount;
        }
        prop->frame = frame;
        if (prop->isActor) {
            ((Struct_gspropprop_actor *)prop)->isMirrored = flipY;
        } else {
            prop->isMirrored = flipY;
        }
    }
}

void gspropprop_draw(Struct_gspropprop_prop *prop, GraphicsBuffers *gfx) {
    f32 position[3];
    f32 rotation[3];

    ml_vec3s_to_vec3f(position, prop->sprite.position);
    if (prop->actor.isModel) {
        s32 id;

        id = _gsproplookup_getModelId(prop);
        rotation[0] = 0.0f;
        rotation[1] = prop->model.yaw * 2.0f;
        rotation[2] = prop->model.roll * 2.0f;
        gspropprop_drawModel(gfx, position, rotation, prop->model.scale * 0.01f, id);
    } else {
        s32 id;

        id = _gsproplookup_getSpriteId(prop);
        gspropprop_drawSprite(gfx, position, prop->sprite.scale * 0.01f, id, prop->sprite.unk0_16, prop->sprite.unk0_13, prop->sprite.unk0_10, prop->sprite.isMirrored, prop->sprite.frame);
    }
}
