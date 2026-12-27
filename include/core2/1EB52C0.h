#ifndef __CORE2_1EB52C0_H__
#define __CORE2_1EB52C0_H__

#include "common.h"

typedef struct {
	s16 unk0;
	s16 unk2;
	f32 unk4;
} unkfunc_800DB9FC_inner;

typedef struct {
	unkfunc_800DB9FC_inner unk0[7];
	f32 unk38[7];
} unkfunc_800DB9FC;

s32 modelRender_getTextureOffset(u8, s32, s32*);
u8 modelRender_newTextureAnim(void);
void modelRender_freeTextureAnims(void);
void func_800DBB5C(void);
void modelRender_defragTextureAnims(void);
void modelRender_freeTextureAnim(u8);
void modelRender_copyTextureAnim(u8, unkfunc_800DB9FC*);
void modelRender_updateTextureAnims(void);
s32 modelRender_getTextureFrameCount(u8, s32);
void modelRender_setTextureOffset(u8, s32, s32);

#endif
