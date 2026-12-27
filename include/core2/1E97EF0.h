#ifndef __CORE2_1E97EF0_H__
#define __CORE2_1E97EF0_H__

#include "common.h"
#include "core2/1EB5980.h"

#include "core2/1EB5980.h"

void mapModel_updateSections();
#ifndef MERGE_OWN_func_800BE9E4
void mapModel_drawPrimarySection(GraphicsBuffers*);
#endif
#ifndef MERGE_OWN_func_800BEA24
void mapModel_drawSecondarySection(GraphicsBuffers*);
#endif
s32 mapModel_getSectionId(s32);
s32 mapModel_checkCollision(f32[3], f32*);
s32 mapModel_getRefPoints();
s32 mapModel_getZoneData();
void mapModel_getCollisionBounds(s32*, s32*);
s32 mapModel_getTrianglesInBounds(f32*, f32*, s16**, s32, f32);
s32 mapModel_checkSphereCollision(f32*, f32*, f32*, f32);
s32 mapModel_checkFloorCollision(f32[3], f32[3], f32[3], s32);
int mapModel_isDrawn();
void mapModel_setColor(s32 arg0, s32 arg1, s32 arg2);
void mapModel_defrag(void);
s32 mapModel_getSectionStatus();
void mapModel_setAppendageVisibility(s32, s32);
s32 mapModel_getLightingType();
s32 mapModel_hasSections();
#endif
