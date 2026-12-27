#include "core2/1EDDA60.h"

void *actor_getAnimCtrlByIndex(s16);
void actor_freeAnimCtrlByIndex(s16 *);

extern FreeList* D_80136E70;

void actor_initAnimCtrlList(void)
{
	D_80136E70 = freelist_new(anctrl_getStructSize(), 0x20);
}

void actor_freeAnimCtrlList(void) {
    freelist_free(D_80136E70);
    D_80136E70 = NULL;
}

void actor_defragAnimCtrlList()
{
    if(D_80136E70)
    {
       D_80136E70 = freelist_defrag(D_80136E70);
    }
}


void *actor_getAnimCtrlByIndex(s16 arg0) {
    void *var_v1;

    if (arg0 != 0) {
        var_v1 = freelist_at(D_80136E70, (s32) arg0);
    } else {
        var_v1 = NULL;
    }
    return var_v1;
}

// The actor's animation controller (from its anim slot at unk8C).
void *actor_getAnimCtrl(Actor *actor) {
    return actor_getAnimCtrlByIndex(actor->unk8C);
}


void *actor_newAnimCtrl(s16 *arg0) {
    s32 sp1C;
    void *temp_v0;

    sp1C = 0;
    temp_v0 = freelist_next(&D_80136E70, &sp1C);
    anctrl_init(temp_v0, 0);
    *arg0 = (s16) sp1C;
    return temp_v0;
}


void actor_newOwnAnimCtrl(s32 arg0) {
    actor_newAnimCtrl(arg0 + 0x8C);
}


void actor_freeAnimCtrlByIndex(s16 *arg0) {
    void *temp_v0;

    temp_v0 = actor_getAnimCtrlByIndex(*arg0);
    if (temp_v0 != NULL) {
        anctrl_releaseAnimation(temp_v0);
        freelist_erase(D_80136E70, (s32) *arg0);
        *arg0 = 0;
    }
}

void actor_freeAnimCtrl(Actor *actor) {
    actor_freeAnimCtrlByIndex(&actor->unk8C);
}
