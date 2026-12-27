#include "gl/spline.h"

// A keyframe or control point prop of the map, linked to the next one of its spline.
typedef struct {
    /* 0x0 */ s16 next;
    /* 0x2 */ s16 position[3];
    /* 0x8 */ u16 hasPrevious : 1;
    /* 0x8 */ u16 visited : 1;
    /* 0x8 */ u16 isNode : 1;
    /* 0x8 */ u16 unk8_3 : 10;
    /* 0x8 */ u16 unk8_2 : 1;
    /* 0x8 */ u16 unk8_1 : 1;
    /* 0x8 */ u16 unk8_0 : 1;
    /* 0xA */ s16 index;
    /* 0xC */ u16 unkC_10 : 6;
    /* 0xC */ u16 unkC_1 : 9;
    /* 0xC */ u16 unkC_0 : 1;
    /* 0xE */ u16 unkE_7 : 9;
    /* 0xE */ u16 unkE_2 : 5;
    /* 0xE */ u16 unkE_0 : 2;
} Struct_glsplineDll_Prop;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 count;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 pad5[3];
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s16 unk10;
} Struct_glsplineDll_Spline;

typedef struct {
    s16 map;
    s16 asset;
} Struct_glsplineDll_MapScript;

extern u8 D_8012762C;

void *_gccubesearch_findPropAndCubeByActorId(s32, s32);
s32 _gccubesearch_getNextProp(s32, s32[3], s32 *, s32 *, s32 *, s32 *, void **);
s32 _gccubeDll_getMaxPropId(void);
s32 _gspropctrl_entrypoint_6(void *);
void *asset_load(s32);
void heap_freeHandle(s16);
s16 heap_allocHandle(s32, s32);
void spline_setCatmullRomEnabled(void *, s32);
s32 spline_addEntry(s16, s16);
SplineNode *spline_getNodes(s32);
void spline_loadScripts(void);
s32 asset_isInflateEnabled(void);
void cube_removeNodePropById(s32);
void *heap_alloc(s32);
void heap_free(void *);
void rare_memcpy(void *, void *, int);

s32 D_80800FC0_glsplineDll[2] = { 0x00000000, 0x002D0001 };

Struct_glsplineDll_MapScript D_80800FC8_glsplineDll[24] = {
    { 13, 0xAFF },
    { 3, 0 },
    { 10, 0 },
    { 7, 0 },
    { 2, 0 },
    { 1, 0 },
    { 4, 0 },
    { 15, 0 },
    { 5, 0 },
    { 16, 0 },
    { 6, 0 },
    { 12, 0 },
    { 18, 0 },
    { 19, 0 },
    { 20, 0 },
    { 21, 0 },
    { 22, 0 },
    { 23, 0 },
    { 24, 0 },
    { 25, 0 },
    { 26, 0 },
    { 17, 0 },
    { -1, 0 },
    { 0, 0 },
};

s32 glsplineDll_readSplineProp(u32 *arg0, s32 *arg1, u32 *arg2, u32 *arg3, u32 *arg4, u32 *arg5, s32 *arg6, void *arg7) {
    s32 temp_v0;

    temp_v0 = (*(s32 *)((s8 *)(arg7) + 4));
    if (!(temp_v0 & 1) && (((u32) (temp_v0 << 0x19) >> 0x1A) == 0xB)) {
        *arg0 = (u32) ((*(s32 *)((s8 *)(arg7) + 8)) << 0x16) >> 0x1F;
        *arg1 = (*(u8 *)((s8 *)(arg7) + 0xA)) & 1;
        *arg2 = (u32) ((*(u32 *)((s8 *)(arg7) + 0xC)) << 0x12) >> 0x16;
        *arg3 = (u32) ((*(s32 *)((s8 *)(arg7) + 8)) << 0x12) >> 0x1F;
        *arg4 = (u32) (*(u32 *)((s8 *)(arg7) + 0xC)) >> 0x17;
        *arg5 = (u32) ((*(u32 *)((s8 *)(arg7) + 0xC)) << 9) >> 0x17;
        *arg6 = _gspropctrl_entrypoint_6(arg7);
        return 1;
    }
    return 0;
}

// Links the keyframe and control point props of the map into splines: every chain that starts at a control point
// becomes one spline, with its keyframes sorted by time.
void glsplineDll_init(SplineContext *context) {
    s32 count;
    s32 i;
    s32 k;
    Struct_glsplineDll_Prop *props;
    s32 position[3];
    s32 next;
    s32 isNode;
    s32 unused[2];
    s32 sp118;
    s32 sp114;
    void *prop;
    u32 sp10C;
    s32 sp108;
    u32 sp104;
    u32 sp100;
    u32 spFC;
    u32 spF8;
    s32 spF4;
    s32 index;
    s32 pointCount;
    s32 nodeCount;
    s32 j;
    s32 remaining;
    s32 floatIndex;
    s32 coordCount;
    SplineNodeList *list;
    s32 *points;
    s32 pointIndex;
    s16 pointsId;
    s16 splineId;
    s16 nodesId;
    f32 *floats;
    Struct_glsplineDll_Spline *spline;
    SplineNode *node;
    SplineNode *nextNode;
    s32 scriptIndex;
    SplineNode temp;
    SplineNode *last;
    s32 unused2[6];
    SplineNode *source;
    u8 *scripts;
    s32 *script;

    context->unk1A8 = asset_isInflateEnabled();
    context->unk184 = heap_allocHandle(0, 0);
    context->unk186 = heap_allocHandle(0, 0);
    context->count = 0;
    count = _gccubeDll_getMaxPropId() + 1;
    if (count > 1) {
        props = heap_alloc(count * sizeof(Struct_glsplineDll_Prop));
        for (i = 0; i < count; i++) {
            (props + i)->next = -1;
        }
        _gccubesearch_getNextProp(0, position, &next, &isNode, &sp118, &sp114, &prop);
        do {
            index = _gccubesearch_getNextProp(1, position, &next, &isNode, &sp118, &sp114, &prop);
            if (index >= 0) {
                (props + index)->index = index;
                (props + index)->next = next;
                (props + index)->isNode = isNode;
                (props + index)->position[0] = position[0];
                (props + index)->position[1] = position[1];
                (props + index)->position[2] = position[2];
                if (glsplineDll_readSplineProp(&sp10C, &sp108, &sp104, &sp100, &spFC, &spF8, &spF4, prop)) {
                    (props + index)->unkC_10 = 0xB;
                    (props + index)->unk8_1 = sp10C;
                    (props + index)->unk8_0 = sp108;
                    (props + index)->unk8_3 = sp104;
                    (props + index)->unk8_2 = sp100;
                    (props + index)->unkC_1 = spFC;
                    (props + index)->unkE_7 = spF8;
                    (props + index)->unkE_2 = spF4;
                } else {
                    (props + index)->unkC_10 = 0;
                }
            }
        } while (index >= 0);
        for (i = 1; i < count; i++) {
            (props + i)->hasPrevious = FALSE;
            if ((props + i)->next >= count || (props + i)->next == -1) {
                (props + i)->next = 0;
            }
        }
        for (i = 1; i < count; i++) {
            if ((props + i)->next > 0) {
                (props + (props + i)->next)->hasPrevious = TRUE;
            }
        }
        for (i = 1; i < count; i++) {
            if ((props + i)->isNode == TRUE) {
                if (((props + i)->hasPrevious == FALSE && (props + i)->next > 0) || ((props + i)->hasPrevious == TRUE && (props + i)->next > 0)) {
                    continue;
                }
                if ((props + i)->hasPrevious == TRUE && (props + i)->next == 0) {
                    continue;
                }
                cube_removeNodePropById(i);
                (props + i)->next = -1;
                (props + i)->isNode = FALSE;
            }
        }
        for (i = 1; i < count; i++) {
            if ((props + i)->next > 0 && !(props + i)->hasPrevious && !(props + i)->isNode) {
                j = 1; pointCount = 1; nodeCount = 0; pointIndex = 0; floatIndex = 5;
                for (; j < count; j++) {
                    (props + j)->visited = FALSE;
                }
                for (j = i; (props + j)->next != 0 && !(props + j)->visited; j = (props + j)->next) {
                    (props + j)->visited = TRUE;
                    if (context) {}
                    if (props) {}
                    pointCount += !(props + j)->isNode ? 1 : 0;
                    nodeCount += !(props + j)->isNode ? 0 : 1;
                }
                pointsId = (heap_allocHandle(0, pointCount * 4) << 16) >> 16;
                points = heap_getHandlePointer(pointsId);
                coordCount = pointCount * 3;
                splineId = heap_allocHandle(0, coordCount * sizeof(f32) + sizeof(Struct_glsplineDll_Spline));
                spline = heap_getHandlePointer(splineId);
                floats = (f32 *) spline;
                spline->count = pointCount;
                spline->unk3 = 0;
                spline->unk8 = 0;
                spline->unkC = 0;
                nodesId = heap_allocHandle(0, nodeCount * sizeof(SplineNode) + 4);
                list = heap_getHandlePointer(nodesId);
                list->count = nodeCount;
                nextNode = list->nodes;
                for (k = i, remaining = list->count; remaining != 0; k = (props + k)->next) {
                    if ((props + k)->isNode == TRUE) {
                        source = _gccubesearch_findPropAndCubeByActorId(k, 0);
                        source->command.unkB = context->count;
                        rare_memcpy(nextNode, source, sizeof(SplineNode));
                        nextNode++;
                        remaining--;
                    }
                }
                last = list->count - 1 + list->nodes;
                do {
                    remaining = 0;
                    for (node = list->nodes; node < last; node++) {
                        nextNode = node + 1;
                        if (node->move.time > nextNode->move.time) {
                            rare_memcpy(&temp, node, sizeof(SplineNode));
                            rare_memcpy(node, nextNode, sizeof(SplineNode));
                            rare_memcpy(nextNode, &temp, sizeof(SplineNode));
                            remaining++;
                        }
                    }
                } while (remaining != 0);
                spline->unk0 = (props + i)->index;
                spline->unk4 = context->unk1A8;
                spline->unk10 = pointsId;
                for (j = i, k = pointCount; k != 0; j = (props + j)->next) {
                    if (!(props + j)->isNode) {
                        floats[floatIndex] = (props + j)->position[0];
                        floats[floatIndex + 1] = (props + j)->position[1];
                        floats[floatIndex + 2] = (props + j)->position[2];
                        floatIndex += 3;
                        points[pointIndex] = (props + j)->index;
                        k--;
                        pointIndex++;
                    }
                }
                spline_addEntry(splineId, nodesId);
            }
        }
        heap_free(props);
    }
    context->time = 0.0f;
    context->scriptAsset = 0;
    context->scriptOffsets = NULL;
    context->scriptCount = 0;
    context->unk194 = 0.0f;
    spline_loadScripts();
    if (context->scriptOffsets != NULL) {
        scripts = asset_load(context->scriptAsset);
        for (i = 0; i < context->count; i++) {
            node = spline_getNodes(i);
            if (node != NULL && node->command.unk4_0 && node->command.unkC_0 && node->command.scriptId != 0) {
                scriptIndex = node->command.scriptId - 1;
                script = (s32 *) (context->scriptOffsets[scriptIndex] + scripts);
                if (script[1] == D_80800FC0_glsplineDll[0] && script[2] == D_80800FC0_glsplineDll[1]) {
                    spline_setCatmullRomEnabled(spline_get(i), 1);
                }
            }
        }
    }
    context->targets = heap_alloc(7 * sizeof(SplineTarget));
    for (i = 0; i < 7; i++) {
        context->targets[i].unk0_31 = FALSE;
    }
}

s32 glsplineDll_getMapScript(void) {
    s32 i;

    for (i = 0; D_80800FC8_glsplineDll[i].map != D_8012762C && D_80800FC8_glsplineDll[i].map != -1; i++) {
    }
    return D_80800FC8_glsplineDll[i].asset;
}

void glsplineDll_free(SplineContext *context) {
    s32 i;
    s16 *first = heap_getHandlePointer(context->unk184);
    s16 *second = heap_getHandlePointer(context->unk186);

    for (i = 0; i < context->count; i++) {
        heap_freeHandle(((Struct_glsplineDll_Spline *) heap_getHandlePointer(first[i]))->unk10);
        heap_freeHandle(first[i]);
        heap_freeHandle(second[i]);
    }
    heap_freeHandle(context->unk184);
    heap_freeHandle(context->unk186);
    context->unk184 = 0;
    context->unk186 = 0;
    heap_free(context->targets);
    context->count = 0;
    context->targets = NULL;
    context->scriptAsset = 0;
    heap_free(context->scriptOffsets);
    context->scriptOffsets = NULL;
    context->scriptCount = 0;
}

// Finds the scripts of the map: each one follows the words 0, 2, 3.
void glsplineDll_loadScripts(SplineContext *context) {
    s32 asset;
    s32 *scripts;
    s32 *word;
    s32 state;
    s32 index;
    s32 offset;

    asset = glsplineDll_getMapScript();
    if (asset != 0) {
        context->scriptAsset = asset;
        scripts = asset_load(asset);
        index = 0;
        state = 0; context->scriptCount = 0; do {
            if (state == 2) {
                state = (scripts[index] == 3) ? 3 : 0;
            }
            if (state == 1) {
                state = (scripts[index] == 2) ? 2 : 0;
            }
            if (state == 0) {
                state = (scripts[index] == 0) ? 1 : 0;
            }
            if (scripts[index] == 0x10005 || scripts[index] == 0x10006) {
                context->scriptCount++;
            }
            index++;
        } while (state != 3);
        context->scriptOffsets = heap_alloc(context->scriptCount * sizeof(s32));
        word = scripts;
        state = 4;
        index = 0;
        offset = 0;
        do {
            if (state == 2) {
                state = (*word == 3) ? 3 : (*word == 0x10005 || *word == 0x10006) ? 4 : 0;
            }
            if (state == 1) {
                state = (*word == 2) ? 2 : 0;
            }
            if (state == 0) {
                state = (*word == 0) ? 1 : 0;
            }
            if (state == 4) {
                context->scriptOffsets[index] = offset;
                state = 0;
                index++;
            }
            word++;
            offset += sizeof(s32);
        } while (state != 3);
        if (scripts) {
        }
        while (*word != 4) {
            context->unk0[(*word >> 16) & 0x7F] = *word & 0xFFFF;
            context->unk80[(*word >> 16) & 0x7F] = *word & 0xFFFF;
            word++;
        }
    }
}
