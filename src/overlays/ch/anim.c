#include "common.h"

typedef struct {
    s16 current;
    u8 pad2[2];
    s32 steps[60];
    s32 parameter;
    s32 animationIndex;
} Struct_chanim_memory;

extern s32 _chanim_resetFlag;
extern s32 _chanim_setFlag;
extern s32 _chanim_setRandomFlag;

void _inantab_addConfiguredAnimationSteps(s32, ActorMarker *, s16 *, s16);
s16 *_anseq_getSequencePointer(s16);
void _anseq_clear(s16 *);
void _anseq_update(s16 *, void *);
s32 actor_getAnimIndex(Actor *);
u32 *actor_resizeAdditionalMem(Actor *, u32, u32);
s16 _anseq_create(void);
u8 *actor_getAdditionalMem(Actor *, s32);
void *actor_getAnimCtrl(Actor *);
void _anSeq_PushStep_2Arg(s32, f32, s32 *, s32, s32);
void _anseq_pushStep3Args(s32, f32, s32 *, s32, s32, s32);

void chanim_resetFlag(s32 arg0, s32 arg1) {
    (*(s32 *)((s8 *)((actor_getAdditionalMem(actorList_getFromMarker(), 0) + (arg1 * 4))) + 4)) = 0;
}

void chanim_setFlag(s32 arg0, s32 arg1, s32 arg2) {
    (*(s32 *)((s8 *)((actor_getAdditionalMem(actorList_getFromMarker(), 0) + (arg1 * 4))) + 4)) = arg2;
}

void chanim_setRandomFlag(s32 arg0, s32 arg1, s32 arg2)
{
  short new_var;
  s32 sp18;
  sp18 = actor_getAdditionalMem(actorList_getFromMarker(), new_var = 0);
  *((s32 *) (((s8 *) (sp18 + (arg1 * 4))) + 4)) = rand_iBounded(0, arg2 + 1);
}

void chanim_addResetStep(s32 arg0, f32 duration, s32 arg2, s32 arg3) {
    do {
        _anSeq_PushStep_2Arg(arg0, duration, &_chanim_resetFlag, arg2, arg3);
    } while (0);
}

void chanim_addSetStep(s32 arg0, f32 duration, s32 arg2, s32 arg3, s32 arg4) {
    do {
        _anseq_pushStep3Args(arg0, duration, &_chanim_setFlag, arg2, arg3, arg4);
    } while (0);
}

void chanim_addRandomStep(s32 arg0, f32 duration, s32 arg2, s32 arg3, s32 arg4) {
    do {
        _anseq_pushStep3Args(arg0, duration, &_chanim_setRandomFlag, arg2, arg3, arg4);
    } while (0);
}

void chanim_stopSequence(s32 arg0) {
    s16 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (*mem != 0) {
        _anseq_free(*mem);
    }
    *mem = 0;
}

void chanim_initSequence(Actor *actor, s32 parameter) {
    s32 i;
    Struct_chanim_memory *mem;

    actor_resizeAdditionalMem(actor, 0, 0xFC);
    mem = actor_getAdditionalMem(actor, 0);
    mem->current = 0;
    mem->animationIndex = 0;
    mem->parameter = parameter;
    for (i = 0; i < 60; i++) {
        mem->steps[i] = 0;
    }
    if (mem->parameter != 0) {
        mem->current = _anseq_create();
    }
}

void chanim_updateAppendageVisibility(Actor *this) {
    s16 *p;

    if (actor_getAnimCtrl(this) != NULL) {
        p = actor_getAdditionalMem(this, 0);
        if (*p != 0) {
            modelRender_setAllAppendageVisibility(p + 2);
        }
    }
}

void chanim_updateSequence(Actor *this) {
    s32 animationIndex;
    Struct_chanim_memory *mem;
    s16 *sequence;

    mem = (Struct_chanim_memory *)actor_getAdditionalMem(this, 0);
    if (actor_getAnimCtrl(this) != NULL && mem->current != 0) {
        sequence = _anseq_getSequencePointer(mem->current);
        animationIndex = actor_getAnimIndex(this);
        if (animationIndex != mem->animationIndex) {
            mem->animationIndex = animationIndex;
            _anseq_clear(sequence);
            if (mem->parameter != 0) {
                _inantab_addConfiguredAnimationSteps(mem->parameter, this->marker, sequence, animationIndex);
            }
        }
        _anseq_update(sequence, actor_getAnimCtrl(this));
    }
}
