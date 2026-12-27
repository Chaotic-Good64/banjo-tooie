#include "core2/1E8BFE0.h"


// Model file header: see ModelBin in AssetStructs.h (first 0x14 bytes match Banjo-Kazooie BKModelBin).

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} Struct_800B2720;

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
} Struct_800B284C;


void *modelbin_getVertexAnimationList(ModelBin *model) {
    if (model->unk28 == 0) {
        return NULL;
    }
    return (u8 *)model + model->unk28;
}

// Model file's geometry type (same as Banjo-Kazooie).
s16 modelbin_getGeoType(ModelBin *model) {
    return model->unkA;
}

// Model file's display list section.
void *modelbin_getGfxList(ModelBin *model) {
    return (u8 *)model + model->unkC;
}

void *modelbin_getCollisionList(Struct_800B2720 *this) {
    if (this == NULL)
        return NULL;

    if (this->unk1C == 0)
        return NULL;

    return (void *)((s32)this + this->unk1C);
}

void *modelbin_getTextureAnimationList(ModelBin *model) {
    if (model->unk24 == 0) {
        return NULL;
    }
    return (u8 *)model + model->unk24;
}

void *modelbin_getMorphList(ModelBin *model) {
    if (model->unk40 == 0) {
        return NULL;
    }
    return (u8 *)model + model->unk40;
}

void *func_800B2784(ModelBin *model) {
    if (model->unk3C == 0) {
        return NULL;
    }
    return (u8 *)model + model->unk3C;
}

void *modelbin_getVtxNormalList(ModelBin *model) {
    if (model->unk38 == 0) {
        return NULL;
    }
    return (u8 *)model + model->unk38;
}

void *modelbin_getLightList(ModelBin *model) {
    if (model->unk30 == 0) {
        return NULL;
    }
    return (u8 *)model + model->unk30;
}

f32 func_800B27D8(ModelBin *model) {
    return model->unk48;
}

void *modelbin_getSkeleton(ModelBin *model) {
    if (model->unk18 == 0) {
        return NULL;
    }
    return (u8 *)model + model->unk18;
}

// Model file's texture section.
void *modelbin_getTextureList(ModelBin *model) {
    return (u8 *)model + model->unk8;
}

void *func_800B2808(ModelBin *model) {
    if (model->unk2C == 0) {
        return NULL;
    }
    return (u8 *)model + model->unk2C;
}

// Model file's section at offset 0x14 (BK: unk14 list), or NULL.
void *modelbin_getUnk14List(ModelBin *model) {
    if (model->unk14 == 0) {
        return NULL;
    }
    return (u8 *)model + model->unk14;
}

//Get Pointer to Vertex Store
VertexStore* modelbin_getVtxList(ModelBin* arg0)
{
	return (void*)((u32)arg0 + arg0->unk10);
}

void *modelbin_getLayerData(Struct_800B284C *this) {
    return (this->unk20 == 0) ? NULL : (void *)((s32)this + this->unk20);
}

void *modelbin_getOptionalLightList(ModelBin *model) {
    if (model->unk34 == 0) {
        return NULL;
    }
    return (u8 *)model + model->unk34;
}
