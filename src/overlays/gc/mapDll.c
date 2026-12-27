#include "gc/mapdll.h"

typedef struct {
    /* 0x00 */ s16 map_id;
    /* 0x02 */ u16 models[2];
    /* 0x06 */ s8 translateMin[3];
    /* 0x09 */ s8 translateMax[3];
    /* 0x0C */ u8 unkC[2];
} MapModelDescription_gcmapDll;

typedef struct {
    /* 0x00 */ void *collisionList;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ ModelBin *model;
    /* 0x10 */ VertexStore *vtxList;
    /* 0x14 */ void *unk14;
    /* 0x18 */ void *unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ void *unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 hasCollision;
    /* 0x2B */ u8 unk2B;
} Struct_gcmapDll_Layer;

typedef struct {
    /* 0x000 */ Struct_gcmapDll_Layer layers[2];
    /* 0x058 */ MapModelDescription_gcmapDll description;
    /* 0x066 */ u8 pad66[0x11];
    /* 0x077 */ u8 unk77;
    /* 0x078 */ u8 pad78[0xD];
    /* 0x085 */ u8 unk85;
    /* 0x086 */ u8 unk86;
    /* 0x087 */ u8 unk87;
    /* 0x088 */ s32 unk88[60];
    /* 0x178 */ UNKfunc_800DBEB0_ARG0 *unk178;
    /* 0x17C */ s32 unk17C;
    /* 0x180 */ s32 min[3];
    /* 0x18C */ s32 max[3];
    /* 0x198 */ s32 totalMin[3];
    /* 0x1A4 */ s32 totalMax[3];
    /* 0x1B0 */ s32 unk1B0;
} Struct_gcmapDll_Map;

s32 _dbtex_copyTextureList(void *);
s32 _glidmake_createModelMeshData(s32, s32);
s32 _glzone_copyLayerFlags(void *);
s32 _rtlight_create(void *, VertexStore *, void *);
s32 _vpmodule_create(void *, VertexStore *, s32 *);
void *vtxList_copy(VertexStore *, s32);
void *modelbin_getTextureAnimationList(ModelBin *);
void *modelbin_getVtxNormalList(ModelBin *);
void *modelbin_getLightList(ModelBin *);
void *modelbin_getLayerData(ModelBin *);
void *modelbin_getOptionalLightList(ModelBin *);
void *modelbin_getCollisionList(ModelBin *);
void *modelbin_getTextureList(ModelBin *);
void _dblight_applyColor(void *, VertexStore *, s32 *);
void _dblight_applyPointLights(void *, VertexStore *, void *);
void _dbtex_freeTextureList(s32);
void _gcmapsects_init(Struct_gcmapDll_Map *);
void _gcmapsects_free(Struct_gcmapDll_Map *);
void _glid_setSecondaryVertexList(s32, void *);
void _glidmake_freeRecord(s32);
void _glzone_freeLayerFlags(s32);
void _idworldmake_initIds(s32, s32);
void _rtlight_free(s32);
void _vpmodule_free(s32, void *);
void vtxList_freeBufferMemory(void *);
void vtxList_applyColor(VertexStore *, s32 *, VertexStore *);
void light_getDefaultColor(s32 *);
void vtxList_getBounds_s32(VertexStore *, s32[3], s32[3]);

MapModelDescription_gcmapDll D_80800F10_gcmapDll[229] = {
    { 161, { 0x1CF9, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 162, { 0x1CF9, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 163, { 0x1CF9, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 164, { 0x1CF9, 0x1CFA }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 165, { 0x1CF9, 0x1CFA }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 166, { 0x1CF9, 0x1CFA }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 167, { 0x1CF9, 0x1CFA }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 395, { 0x1CF9, 0x1CFA }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 403, { 0x1CF9, 0x1CFA }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 168, { 0x1CFB, 0x1CFC }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 169, { 0x1CFB, 0x1CFC }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 170, { 0x1CFB, 0x1CFC }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 171, { 0x1CFB, 0x1CFC }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 172, { 0x1CFB, 0x1CFC }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 396, { 0x1DBB, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 397, { 0x1DBB, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 404, { 0x1DBB, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 405, { 0x1DBB, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 398, { 0x1DB9, 0x1DBA }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 399, { 0x1DB9, 0x1DBA }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 406, { 0x1DB9, 0x1DBA }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 407, { 0x1DB9, 0x1DBA }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 400, { 0x1DC1, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 408, { 0x1DC1, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 382, { 0x1DD2, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 409, { 0x1DD1, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 401, { 0x1DD0, 0x1DD3 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 402, { 0x1DD0, 0x1DD3 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 412, { 0x1DBD, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 413, { 0x1DBD, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 344, { 0x80B, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 345, { 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 175, { 0x1CF9, 0x1CFA }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 371, { 0x1D08, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 174, { 0x1CFE, 0x1CFF }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 173, { 0x1CFD, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 321, { 0x1D04, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 182, { 0x1D00, 0x1D05 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 183, { 0x1D01, 0x1D02 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 184, { 0x1D0A, 0x1D0B }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 185, { 0x1D0C, 0x1D0D }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 186, { 0x1D0E, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 187, { 0x1D0F, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 188, { 0x1D10, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 196, { 0x1D11, 0x1D12 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 197, { 0x1D13, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 198, { 0x1D14, 0 }, { 0, -1, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 200, { 0x1D14, 0 }, { 0, -1, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 201, { 0x1D14, 0 }, { 0, -1, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 375, { 0x1D15, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 376, { 0x1D16, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 377, { 0x1D17, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 378, { 0x1D15, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 383, { 0x1D14, 0 }, { 0, -1, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 199, { 0x1D25, 0x1D36 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 202, { 0x1D19, 0x1D32 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 203, { 0x1D1A, 0x1D28 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 204, { 0x1D1B, 0x1D2D }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 205, { 0x1D1C, 0x1D30 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 206, { 0x1D1D, 0x1D26 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 207, { 0x1D1E, 0x1D2B }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 208, { 0x1D1F, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 209, { 0x1D20, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 210, { 0x1D21, 0x1D2A }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 211, { 0x1D22, 0x1D2E }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 212, { 0x1D23, 0x1D29 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 215, { 0x1D24, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 217, { 0x1D01, 0x1D02 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 216, { 0x1D2C, 0x1D37 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 218, { 0x1D2F, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 219, { 0x1D27, 0x1D31 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 220, { 0x1D34, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 355, { 0x1D35, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 233, { 0x1D00, 0x1D05 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 289, { 0x1D33, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 367, { 0x1D25, 0x1D36 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 368, { 0x1D25, 0x1D36 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 214, { 0x1D38, 0x1D44 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 292, { 0x1D38, 0x1D44 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 213, { 0x1D00, 0x1D05 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 221, { 0x1D41, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 222, { 0x1D42, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 223, { 0x1D42, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 224, { 0x1D42, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 225, { 0x1D39, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 315, { 0x1D39, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 226, { 0x1D3B, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 0 } },
    { 227, { 0x1D3A, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 228, { 0x1D46, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 0 } },
    { 379, { 0x1D4B, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 229, { 0x1D46, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 0 } },
    { 380, { 0x1D4B, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 230, { 0x1D40, 0x1D45 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 316, { 0x1D40, 0x1D45 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 231, { 0x1D3C, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 234, { 0x1D3D, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 235, { 0x1D3E, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 236, { 0x1D3F, 0x1D4A }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 249, { 0x1D43, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 374, { 0x1D01, 0x1D02 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 390, { 0x1D42, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 237, { 0x1D57, 0x1D63 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 238, { 0x1D59, 0x1D5A }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 239, { 0x1D01, 0x1D02 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 241, { 0x1D4C, 0x1D64 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 244, { 0x1D4D, 0x1D4E }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 246, { 0x1D4F, 0x1D50 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 247, { 0x1D51, 0x1D52 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 248, { 0x1D53, 0x1D54 }, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 0 } },
    { 250, { 0x1D55, 0x1D5D }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 252, { 0x1D58, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 255, { 0x1D5B, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 288, { 0x1D00, 0x1D07 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 385, { 0x1D60, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 386, { 0x1D60, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 293, { 0x1D5F, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 294, { 0x1D5E, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 388, { 0x1D61, 0x1D62 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 423, { 0, 0x1D5C }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 422, { 0x729, 0x736 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 424, { 0, 0x1D5C }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 425, { 0, 0x1D5C }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 274, { 0x1D66, 0x1D72 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 275, { 0x1D6B, 0x1D75 }, { 0, 3, 0 }, { 0, -4, 0 }, { 0, 1 } },
    { 276, { 0x1D6E, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 277, { 0x1D6F, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 278, { 0x1D69, 0x1D6A }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 279, { 0x1D6C, 0x1D6D }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 280, { 0x1D68, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 281, { 0x1D70, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 282, { 0x1D71, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 283, { 0x1D67, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 286, { 0x1D00, 0x1D05 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 290, { 0x1D03, 0x1D06 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 291, { 0x1D73, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 387, { 0x1D73, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 369, { 0x1D01, 0x1D02 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 256, { 0x1D76, 0x1D88 }, { 4, 0, 4 }, { -3, 1, -3 }, { 0, 0 } },
    { 257, { 0x1D77, 0x1D87 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 258, { 0x1D7D, 0x1D8C }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 259, { 0x1D82, 0x1D95 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 260, { 0x1D7E, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 261, { 0x1D7B, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 262, { 0x1D78, 0x1D8F }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 263, { 0x1D80, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 264, { 0x1D79, 0x1D90 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 265, { 0x1D7F, 0x1D94 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 266, { 0x1D8A, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 267, { 0x1D7A, 0x1D91 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 268, { 0x1D84, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 269, { 0x1D85, 0x1D89 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 270, { 0x1D83, 0x1D92 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 271, { 0x1D7C, 0x1D93 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 272, { 0x1D8B, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 273, { 0x1D81, 0x1D86 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 287, { 0x1D00, 0x1D05 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 370, { 0x1D01, 0x1D02 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 381, { 0x1D8A, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 354, { 0x1D8D, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 391, { 0x1D8E, 0x1D96 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 295, { 0x1D99, 0x1D9A }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 296, { 0x1D9B, 0x1D9C }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 297, { 0x1DA0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 298, { 0x1D9E, 0x1D9F }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 299, { 0x1DA5, 0x1DA9 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 300, { 0x1DA6, 0x1DAA }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 301, { 0x1DA3, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 302, { 0x1DA7, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 303, { 0x1DA7, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 304, { 0x1DA7, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 305, { 0x1D9D, 0x1DA8 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 306, { 0x1DA1, 0x1DA2 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 307, { 0x1DA4, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 0 } },
    { 308, { 0x1D01, 0x1D02 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 309, { 0x1D00, 0x1D05 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 384, { 0x1DA7, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 310, { 0x1DAB, 0x1DB3 }, { -3, 0, -3 }, { 3, 1, 0 }, { 0, 0 } },
    { 311, { 0x1DB1, 0x1DB2 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 312, { 0x1DB0, 0x1DB6 }, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 0 } },
    { 313, { 0x1DB5, 0x1DB7 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 314, { 0x1DAC, 0x1DB4 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 317, { 0x1DAD, 0x1DAE }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 318, { 0x1D01, 0x1D02 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 319, { 0x1D01, 0x1D02 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 320, { 0x1D00, 0x1D05 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 389, { 0x1DB1, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 392, { 0x1DB5, 0x1DB7 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 353, { 0x1DAB, 0x1DB3 }, { -3, 0, -3 }, { 3, 1, 0 }, { 0, 0 } },
    { 349, { 0x1DB9, 0x1DBA }, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 0 } },
    { 410, { 0x1DBF, 0x1DBA }, { 0, 0, 0 }, { 0, 1, 0 }, { 0, 1 } },
    { 350, { 0x1DBC, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 351, { 0x1DBD, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 352, { 0x1DBB, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 393, { 0x1DBD, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 394, { 0x1DBE, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 322, { 0x1DC1, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 323, { 0x1DD0, 0x1DD3 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 324, { 0x1DD1, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 411, { 0x1DD2, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 325, { 0x1DCF, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 326, { 0x1DCF, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 327, { 0x1DCF, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 328, { 0x1DCF, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 329, { 0x1DCF, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 330, { 0x1DCF, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 331, { 0x1DCF, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 332, { 0x1DCF, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 333, { 0x1DCF, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 334, { 0x1DCF, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 335, { 0x1DC2, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 336, { 0x1DC7, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 337, { 0x1DC3, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 338, { 0x1DC4, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 339, { 0x1DCE, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 340, { 0x1DC5, 0x1DC6 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 343, { 0x1D00, 0x1D05 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 341, { 0x1DC8, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 0 } },
    { 342, { 0x1D01, 0x1D02 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 346, { 0x1DC9, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 347, { 0x1DCC, 0x1DCD }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 348, { 0x1DCA, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 357, { 0x1D34, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 356, { 0x1D8D, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 358, { 0x1D16, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 359, { 0x1D0A, 0x1D0B }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 1 } },
    { 360, { 0x1D9B, 0x1D9C }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 361, { 0x1DD0, 0x1DD3 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 362, { 0x1DBB, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
    { 0, { 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0 } },
};

s16 D_80801B98_gcmapDll[2][2] = {
    { 1, 0 },
    { 2, 1 },
};

s16 D_80801BA0_gcmapDll[2][2] = {
    { 1, 1 },
    { 2, 0 },
};

s16 D_80801BA8_gcmapDll[2][2] = {
    { 1, 0 },
    { 2, 1 },
};

s16 D_80801BB0_gcmapDll[2][2] = {
    { 1, 1 },
    { 2, 0 },
};

s16 D_80801BB8_gcmapDll[4][2] = {
    { 1, 1 },
    { 2, 0 },
    { 3, 1 },
    { 4, 0 },
};

s16 D_80801BC8_gcmapDll[4][2] = {
    { 1, 0 },
    { 2, 1 },
    { 3, 0 },
    { 4, 1 },
};

s16 D_80801BD8_gcmapDll[4][2] = {
    { 1, 0 },
    { 2, 0 },
    { 3, 1 },
    { 4, 0 },
};

s16 D_80801BE8_gcmapDll[26][2] = {
    { 0xB8, 1500 },
    { 0x178, 800 },
    { 0x166, 800 },
    { 0xDC, 800 },
    { 0xF9, 2200 },
    { 0x181, 2600 },
    { 0xFC, 1800 },
    { 0x1A7, 1750 },
    { 0x1A8, 1750 },
    { 0x1A9, 1750 },
    { 0x112, 1500 },
    { 0x123, 1000 },
    { 0x106, 1100 },
    { 0x108, 1100 },
    { 0x10B, 1100 },
    { 0x10E, 1000 },
    { 0x162, 800 },
    { 0x128, 1000 },
    { 0x136, 1500 },
    { 0x139, 1600 },
    { 0x143, 800 },
    { 0x183, 1000 },
    { 0x164, 800 },
    { 0x165, 800 },
    { -1, 1300 },
    { 0, 0 },
};

MapModelDescription_gcmapDll *gcmapDll_findDescription(s32 arg0) {
    MapModelDescription_gcmapDll *v1;
    for (v1 = &D_80800F10_gcmapDll[0]; v1->map_id != 0; v1++) {
        if (arg0 == v1->map_id) {
            return v1;
        }
    }
    return NULL;
}

s32 mapModel_hasDescription(s32 map_id) {
    MapModelDescription_gcmapDll *i_ptr;
    for (i_ptr = D_80800F10_gcmapDll; i_ptr->map_id != 0; i_ptr++) {
        if (map_id == i_ptr->map_id) {
            return TRUE;
        }
    }
    return FALSE;
}

void gcmapDll_updateLighting(Struct_gcmapDll_Map *map) {
    s32 position[3];
    void *lights;
    void *list;

    light_getDefaultColor(position);
    lights = (map->layers[0].model && gcbound_getViewportCount() < 3) ? modelbin_getLightList(map->layers[0].model) : NULL;
    if (lights) {
        _dblight_applyColor(lights, map->layers[0].vtxList, position);
        _dblight_applyPointLights(lights, map->layers[0].vtxList, modelbin_getVtxNormalList(map->layers[0].model));
    }
    if (lights) {
        map->layers[0].unk8 = _rtlight_create(lights, map->layers[0].vtxList, modelbin_getVtxNormalList(map->layers[0].model));
    } else {
        map->layers[0].unk8 = 0;
    }
    lights = (map->layers[1].model && gcbound_getViewportCount() < 3) ? modelbin_getLightList(map->layers[1].model) : NULL;
    if (lights) {
        _dblight_applyColor(lights, map->layers[1].vtxList, position);
        _dblight_applyPointLights(lights, map->layers[1].vtxList, modelbin_getVtxNormalList(map->layers[1].model));
    }
    if (lights) {
        map->layers[1].unk8 = _rtlight_create(lights, map->layers[1].vtxList, modelbin_getVtxNormalList(map->layers[1].model));
    } else {
        map->layers[1].unk8 = 0;
    }
    if (map->layers[0].model && gcbound_getViewportCount() < 3 && (map->layers[0].unk18 = modelbin_getOptionalLightList(map->layers[0].model))) {
        map->layers[0].unk1C = _vpmodule_create(map->layers[0].unk18, map->layers[0].vtxList, position);
    } else {
        map->layers[0].unk1C = 0;
    }
    if (map->layers[1].model && gcbound_getViewportCount() < 3 && (map->layers[1].unk18 = modelbin_getOptionalLightList(map->layers[1].model))) {
        map->layers[1].unk1C = _vpmodule_create(map->layers[1].unk18, map->layers[1].vtxList, position);
    } else {
        map->layers[1].unk1C = 0;
    }
    if (map->layers[0].model && !map->layers[0].unk18 && !map->layers[0].unk8) {
        vtxList_applyColor(map->layers[0].vtxList, position, map->layers[0].vtxList);
    }
    if (map->layers[1].model && !map->layers[1].unk18 && !map->layers[1].unk8) {
        vtxList_applyColor(map->layers[1].vtxList, position, map->layers[1].vtxList);
    }
    list = (map->layers[0].model && gcbound_getViewportCount() < 3) ? modelbin_getTextureAnimationList(map->layers[0].model) : NULL;
    if (list) {
        map->layers[0].unk4 = _glidmake_createModelMeshData(map->description.models[0], 0);
    } else {
        map->layers[0].unk4 = 0;
    }
    if (map->layers[0].unk4) {
        _idworldmake_initIds(map->layers[0].unk4, 1);
    }
    list = (map->layers[1].model && gcbound_getViewportCount() < 3) ? modelbin_getTextureAnimationList(map->layers[1].model) : NULL;
    if (list) {
        map->layers[1].unk4 = _glidmake_createModelMeshData(map->description.models[1], 0);
    } else {
        map->layers[1].unk4 = 0;
    }
    if (map->layers[1].unk4) {
        _idworldmake_initIds(map->layers[1].unk4, 1);
    }
    if (map->layers[0].vtxList && map->description.unkC[0]) {
        map->layers[0].unk14 = vtxList_copy(map->layers[0].vtxList, 1);
    } else {
        map->layers[0].unk14 = NULL;
    }
    if (map->layers[1].vtxList && map->description.unkC[1]) {
        map->layers[1].unk14 = vtxList_copy(map->layers[1].vtxList, 1);
    } else {
        map->layers[1].unk14 = NULL;
    }
    if (map->layers[0].unk4 && map->layers[0].unk14) {
        _glid_setSecondaryVertexList(map->layers[0].unk4, map->layers[0].unk14);
    }
    if (map->layers[1].unk4 && map->layers[1].unk14) {
        _glid_setSecondaryVertexList(map->layers[1].unk4, map->layers[1].unk14);
    }
}

void gcmapDll_getLayerBounds(Struct_gcmapDll_Map *map, s32 arg1, s32 min[3], s32 max[3]) {
    s32 pad;
    VertexStore *vtx;

    vtx = map->layers[arg1].vtxList;
    if (vtx != NULL) {
        vtxList_getBounds_s32(vtx, min, max);
        return;
    }
    switch (map_getCurrent()) {
        case 0x1A7:
            min[0] = -18000;
            min[1] = -6000;
            min[2] = -16000;
            max[0] = 3000;
            max[1] = 12000;
            max[2] = 15000;
            break;
        case 0x1A8:
            min[0] = -20000;
            min[1] = -8000;
            min[2] = -3000;
            max[0] = 7000;
            max[1] = 2000;
            max[2] = 15000;
            break;
        case 0x1A9:
            min[0] = 1000;
            min[1] = -12000;
            min[2] = -13000;
            max[0] = 17000;
            max[1] = 0;
            max[2] = 12000;
            break;
        case 0x159:
            min[0] = min[1] = min[2] = -100;
            max[0] = max[1] = max[2] = 100;
            break;
    }
}

void gcmapDll_getMapBounds(Struct_gcmapDll_Map *map) {
    s32 i;
    s32 min[3];
    s32 max[3];

    gcmapDll_getLayerBounds(map, 0, map->min, map->max);
    ml_vec3i_copy(map->totalMin, map->min);
    ml_vec3i_copy(map->totalMax, map->max);
    if (map->layers[1].model) {
        gcmapDll_getLayerBounds(map, 1, min, max);
        for (i = 0; i < 3; i++) {
            if (min[i] < map->totalMin[i]) {
                map->totalMin[i] = min[i];
            }
            if (map->totalMax[i] < max[i]) {
                map->totalMax[i] = max[i];
            }
        }
    }
}

void gcmapDll_setAppendageVisibility(Struct_gcmapDll_Map *map, s16 (*values)[2], s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        mapModel_setAppendageVisibility(values[i][0], values[i][1]);
    }
}

void gcmapDll_updateAppendageVisibility(Struct_gcmapDll_Map *map) {
    switch (map_getCurrent()) {
    case MAP_A1_CS_INTRO:
    case MAP_A2_CS_DRILL_START:
    case MAP_A3_CS_DRILL_BOULDER:
    case MAP_A4_CS_MAGIC_LIFT_BOULDER:
    case MAP_A5_CS_REVENGE:
    case MAP_A6_CS_WITCHES_LEAVE:
    case MAP_18B_CS_STARTUP_INTRO:
        gcmapDll_setAppendageVisibility(map, D_80801B98_gcmapDll, 2);
        break;
    case MAP_A7_CS_HOUSE_DESTROYED:
    case MAP_AF_SM_SPIRAL_MOUNTAIN:
    case MAP_193_CS_BOTTLES_REVIVED:
        gcmapDll_setAppendageVisibility(map, D_80801BA0_gcmapDll, 2);
        break;
    case MAP_B7_MT_MUMBO:
    case MAP_D9_GGM_MUMBO:
    case MAP_EF_JRL_MUMBO:
    case MAP_13E_CCL_MUMBO:
    case MAP_13F_CCL_MINGY_JONGO:
    case MAP_156_IOH_MUMBO:
    case MAP_171_TDL_MUMBO:
    case MAP_172_GI_MUMBO:
    case MAP_176_WW_MUMBO:
        gcmapDll_setAppendageVisibility(map, D_80801BB0_gcmapDll, 2);
        break;
    case MAP_134_HP_MUMBO:
        gcmapDll_setAppendageVisibility(map, D_80801BA8_gcmapDll, 2);
        break;
    case MAP_160_CK_GUN_CHAMBER:
        if (flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED)) {
            gcmapDll_setAppendageVisibility(map, D_80801BC8_gcmapDll, 4);
        } else {
            gcmapDll_setAppendageVisibility(map, D_80801BB8_gcmapDll, 4);
        }
        break;
    case MAP_18C_BOB_EXPLANATION:
        gcmapDll_setAppendageVisibility(map, D_80801BB8_gcmapDll, 4);
        break;
    case MAP_18D_ENERGY_GAINED_BOB:
        gcmapDll_setAppendageVisibility(map, D_80801BD8_gcmapDll, 4);
        break;
    case MAP_194_CS_ABOUT_TO_BOB:
    case MAP_195_CS_LETS_FIX_BOTTLES:
        gcmapDll_setAppendageVisibility(map, D_80801BC8_gcmapDll, 4);
        break;
    }
}

void gcmapDll_init(Struct_gcmapDll_Map *map) {
    s32 i;

    for (i = 0; i < 60; i++) {
        map->unk88[i] = 0;
    }
    mapModel_setAppendageVisibility(1, 0);
    gcmapDll_updateAppendageVisibility(map);
    map->unk85 = map->unk86 = map->unk87 = 0xFF;
    map->unk17C = 0;
    rare_memcpy(&map->description, gcmapDll_findDescription(map_getCurrent()), sizeof(MapModelDescription_gcmapDll));
    map->layers[0].unk29 = map->layers[1].unk29 = 0;
    map->layers[0].unk14 = map->layers[1].unk14 = NULL;
    if (map->description.models[0]) {
        map->layers[0].model = asset_load(map->description.models[0]);
        asset_setLastLoadedLocked(1);
        asset_setLastLoadedPinned(1);
        map->layers[0].collisionList = modelbin_getCollisionList(map->layers[0].model);
        map->layers[0].vtxList = modelbin_getVtxList(map->layers[0].model);
        map->layers[0].unk20 = modelbin_getLayerData(map->layers[0].model);
        if (map->layers[0].unk20 && map_hasSectionFlag(0x80)) {
            map->unk17C = _glzone_copyLayerFlags(map->layers[0].unk20);
        }
    } else {
        map->layers[0].model = NULL;
        map->layers[0].collisionList = NULL;
        map->layers[0].vtxList = NULL;
        map->layers[0].unk20 = NULL;
    }
    map->unk1B0 = 0;
    if (map->description.models[1]) {
        map->layers[1].model = asset_load(map->description.models[1]);
        asset_setLastLoadedLocked(1);
        asset_setLastLoadedPinned(1);
        map->layers[1].collisionList = modelbin_getCollisionList(map->layers[1].model);
        map->layers[1].vtxList = modelbin_getVtxList(map->layers[1].model);
        map->layers[1].unk20 = modelbin_getLayerData(map->layers[1].model);
    } else {
        map->layers[1].model = NULL;
        map->layers[1].collisionList = NULL;
        map->layers[1].vtxList = NULL;
        map->layers[1].unk20 = NULL;
    }
    map->unk178 = refPoints_new();
    map->layers[0].unk28 = map->layers[0].model ? asset_getModelVariant(map->description.models[0]) : 0;
    map->layers[1].unk28 = map->layers[1].model ? asset_getModelVariant(map->description.models[1]) : 0;
    map->layers[0].hasCollision = map->layers[0].collisionList ? TRUE : FALSE;
    map->layers[1].hasCollision = map->layers[1].collisionList ? TRUE : FALSE;
    _gcmapsects_init(map);
    gcmapDll_getMapBounds(map);
    map->layers[0].unk2B = map->layers[1].unk2B = 1;
}

void gcmapDll_freeLayer(Struct_gcmapDll_Map *map, s32 index) {
    Struct_gcmapDll_Layer *layer = &map->layers[index];

    if (layer->unk24) {
        _dbtex_freeTextureList(layer->unk24);
        layer->unk24 = 0;
    }
    if (layer->unk14) {
        vtxList_freeBufferMemory(layer->unk14);
    }
    if (layer->unk4) {
        _glidmake_freeRecord(layer->unk4);
    }
    if (layer->unk8) {
        _rtlight_free(layer->unk8);
        layer->unk8 = 0;
    }
    if (layer->unk1C) {
        _vpmodule_free(layer->unk1C, layer->unk18);
        layer->unk1C = 0;
    }
}

void gcmapDll_free(Struct_gcmapDll_Map *map) {
    s32 i;

    for (i = 0; i < 2; i++) {
        gcmapDll_freeLayer(map, i);
    }
    if (map->layers[0].model) {
        asset_setLocked(map->description.models[0], 0);
        asset_setPinned(map->description.models[0], 0);
        asset_free(map->description.models[0]);
        map->layers[0].model = NULL;
    }
    if (map->layers[1].model) {
        asset_setLocked(map->description.models[1], 0);
        asset_setPinned(map->description.models[1], 0);
        asset_free(map->description.models[1]);
        map->layers[1].model = NULL;
    }
    if (map->unk17C) {
        _glzone_freeLayerFlags(map->unk17C);
    }
    refPoints_free(map->unk178);
    if (map->unk77) {
        _gcmapsects_free(map);
    }
}

s32 gcmapDll_getCubeSize(void) {
    s32 mapId = map_getCurrent();
    s32 i;

    for (i = 0; D_80801BE8_gcmapDll[i][0] != -1; i++) {
        if (mapId == D_80801BE8_gcmapDll[i][0]) {
            break;
        }
    }
    return D_80801BE8_gcmapDll[i][1];
}

void gcmapDll_loadTextures(Struct_gcmapDll_Map *map, s32 mapId) {
    MapModelDescription_gcmapDll *description = gcmapDll_findDescription(mapId);

    if (description->models[0]) {
        asset_forceLoad();
        map->layers[0].unk24 = _dbtex_copyTextureList(modelbin_getTextureList(asset_load(description->models[0])));
    }
    if (description->models[1]) {
        asset_forceLoad();
        map->layers[1].unk24 = _dbtex_copyTextureList(modelbin_getTextureList(asset_load(description->models[1])));
    }
}
