#include "core2/1ED8C80.h"

extern s32 D_80135A50;


s32 actorList_getSize(void);
typedef struct { u8 pad[0x70]; u32 hi : 28; u32 b : 1; u32 lo : 3; } BF_w70_3;
extern s32 D_80124390;

extern s32 D_80124394;


void actor_initSystem(void)
{
	D_80135A50 = 0;
	//Create New Actor Vector
	actorList_new();
	//Create new freelist (anctrl_getStructSize(), 0x20)
	actor_initAnimCtrlList();
	//Create new freelist (0x2C,8)
	actor_initShadowData();
	//Create new freelist (0x48,8)
	actor_initPathList();
	//Create new freelist (0x8,0)
	actor_initGlidList();
	//Nothing
	func_80106A20();
	//Create new freelist (0x18,0xC)
	actor_initStorage();
	actor_initStorageSpeed();
}

void actor_callDestroyOnce(Actor* actor)
{
	ActorData* temp_v0;

	if (!(actor->unk64_26))
	{
		temp_v0 = actor_getActorData(actor);
		if (temp_v0->destroy_func != NULL)
		{
			temp_v0->destroy_func(actor);
		}
		actor->unk64_26 = 1;
	}
}

void actor_destroyAll(void)
{
	s32 actorIterator;
	Actor* actor;

	event_sendToAllActors(0x93, 0);
	actor = actorList_getLast(&actorIterator);
	while (actor != NULL)
	{
		actor_callDestroyOnce(actor);
		actor = actorList_getNext(&actorIterator);
	}
}

void actor_freeResources(Actor* arg0)
{
	ActorMarker* temp_s0;
	u32 var_s0;

	temp_s0 = arg0->marker;
	actor_freeModelResources(arg0);
	actor_freeShadowDataIfPresent(arg0);
	if (arg0->unk7C_0)
	{
		spline_removeFacingTarget(actor_getPathState(arg0)->unk24_6);
		actor_removePathState(arg0);
	}
	temp_s0->unk24_22 = 0;
	actor_freeAnimCtrl(arg0);
	_subaddieaudioloop_freeActorSource(arg0);
	actor_removeShadowData(arg0);
	actor_freeStorageRecord(arg0);
	for (var_s0 = 0; var_s0 < 3; var_s0++)
	{
		actor_resizeAdditionalMem(arg0, var_s0, 0U);
	}
}

extern s32 D_80127194;

void actor_freeSystem(void)
{
	s32 actorIterator;
	Actor* actor;

	event_sendToAllActors(0x93, 0);
	for (actor = actorList_getLast(&actorIterator); actor != NULL; actor = actorList_getNext(&actorIterator))
	{
		actor_callDestroyOnce(actor);
		actor_freeResources(actor);
		if (actor->marker != NULL)
		{
			actorMarker_removeAndFree(actor->marker);
		}
		actor->marker = NULL;
	}
	D_80135A50 = 0;
	D_80127194 = 0;
	actor_freeAnimCtrlList();
	actor_freeShadowData();
	actor_freePathList();
	actor_freeGlidList();
	actorList_free();
	actor_freeLighting();
	actor_freeStorage();
	actor_freeAnimations();
}

void actor_updateAll(void)
{
	Actor* actor;
	ActorData* temp_v0;
	s32 actorIterator;
	f32 sp40[3];
	s32 pad;
	ActorMarker* temp_s1;
	s32 var_s3;

	if (mapModel_getZoneData() != 0)
	{
		var_s3 = 1;
	}
	else
	{
		var_s3 = 0;
		if (1) {}
	}
	player_cacheActiveState();
	if (func_800DB9B0() != 0)
	{
		camera_getCoords(sp40);
	}
	else
	{
		player_getCachedCoords(sp40);
	}

	actor = actorList_getLast(&actorIterator);
	//Loop through all actors
	while (actor != NULL)
	{
		temp_s1 = actor->marker;
		if (!(actor->unk64_17))
		{
			if (actor->unk74_4)
			{
				if (actor_isInUpdateRange(actor, sp40) != 0)
				{
					actor_getActorData(actor)->unk10_func(actor);
				}
			}
			else
			{
				actor_callInitOnce(actor);
				if (actor_isInUpdateRange(actor, sp40) != 0)
				{
					temp_v0 = actor_getActorData(actor);
					//If there is an update function for the actor call it
					if (temp_v0->update_func != NULL)
					{
						temp_v0->update_func(actor);
					}
				}
			}
			if ((actor->unk8C != 0) && (actor->unk74_27))
			{
				//Animate Actors
				anctrl_update(actor_getAnimCtrl(actor));
			}
			if (actor->unk90 != 0)
			{
				actor_updateGlid(actor);
			}
			if (actor->unk79_0)
			{
				_subaddiefade_updateAlpha(actor);
			}
			if (actor->unk94_20 != 0)
			{
				actor_updateStorageState(actor);
			}
			if (actor->unk8E != 0)
			{
				actor_updateShadowColor(actor);
			}
			if (actor->unk7A_3)
			{
				_chbounce_updateMotion(actor);
				actor_updateMarkerTransform(actor);
				if (var_s3 != 0)
				{
					_subaddiezone_update(actor);
				}
			}
			else if (!(actor->unk74_5))
			{
				actor_updateMarkerTransform(actor);
				if (var_s3 != 0)
				{
					_subaddiezone_update(actor);
				}
			}
			else
			{
				temp_s1->unk28_23 = ml_normalizeAngle_f(actor->rotation[1]);
				temp_s1->unk24_7 = ml_normalizeAngle_f(actor->rotation[0]);
				temp_s1->unk28_14 = ml_normalizeAngle_f(actor->rotation[2]);
			}
			actor_updateShadow(actor);
		}
		actor = actorList_getNext(&actorIterator);

	}
	actor_updateAnimations();
}

void actor_free(Actor* actor)
{
	ActorMarker* sp1C;

	sp1C = actor->marker;
	actor_callDestroyOnce(actor);
	actor_freeResources(actor);
	actorList_erase(sp1C->unk18_5);
	actorMarker_removeAndFree(sp1C);
}


void actorMarker_mark_delete(ActorMarker* a0)
{
    actor_mark_delete(actorList_getFromMarker(a0));
}

void actor_mark_delete(Actor* actor)
{
	Actor* temp_v0;
	ActorMarker* temp_a2;
	actor->unk64_17 = 1;
	D_80135A50++;
	temp_a2 = actor->unk40;
	if (temp_a2 != 0 && actor->unk6C_9 != 0x243)
	{
		temp_v0 = actorList_getFromMarker(actor->unk40);
		temp_v0->unk64_17 = 1;
		actor->unk40 = 0;
		temp_v0->unk40 = 0;
		D_80135A50++;
	}
	actor->unk7A_2 = 0;
	actor->unk74_24 = actor->unk7A_2;
}

//Remove all actors that are marked for deletion
void actor_freeDeleted(void)
{
	Actor* actor;
	s32 actorIterator;

	if (D_80135A50 > 0)
	{
		for (actor = actorList_getLast(&actorIterator); actor != NULL; actor = actorList_getNext(&actorIterator))
		{
			if (actor->unk64_17)
			{
				actor_free(actor);
			}
		}
		D_80135A50 = 0;
	}
}

void func_800FFBE4(void) {
}

void func_800FFC3C(void);

void func_800FFBEC()
{
    func_800FFC3C();
    actor_resetAnimationFlags();
}

void func_800FFC14()
{
    func_800FFC3C();
    actor_resetAnimationFlags();
}

typedef struct {
    u8 pad0[0x7E];
    u8 pad7E_5 : 3;
    u8 unk7E_4 : 1;
    u8 pad7E_0 : 4;
} Struct_800FFC3C;

void func_800FFC3C(void) {
    Actor *actor;
    s32 index;

    for (actor = actorList_getLast(&index); actor != NULL; actor = actorList_getNext(&index)) {
        ((Struct_800FFC3C *)actor)->unk7E_4 = FALSE;
    }
}

void func_800FFC90(void) {
    Actor *actor;
    s32 index;

    for (actor = actorList_getLast(&index); actor != NULL; actor = actorList_getNext(&index)) {
        if (actor->unk7C_12 && actor->unk70_24) {
            actor->unk70_23 = (s32)actor->unk70_23 ^ 1;
        }
    }
}

void func_800FFD10(s32 arg0) {
    Actor *var_s0;
    Actor *var_v0;
    s32 var_s1;

    if (arg0 == 1) {
        var_s1 = 0xA;
    } else {
        var_s1 = actorList_getSize();
    }
    var_v0 = actorList_getAtWrappedIndex(&D_80124390);
    var_s0 = var_v0;
    if ((var_v0 != NULL) && (var_s1 > 0)) {
loop_5:
        if ((((BF_w70_3 *)(var_v0))->b) && (actor_isModelAssetLoaded(var_s0) == 0)) {
            actor_freeModelResources(var_s0);
        }
        var_v0 = actorList_getPrevWrapped(&D_80124390);
        var_s0 = var_v0;
        var_s1 -= 1;
        if ((var_v0 != NULL) && (var_s1 > 0)) {
            goto loop_5;
        }
    }
}

void actor_freeAllModelResources(void) {
    Actor *actor;
    s32 sp20;

    for (actor = actorList_getLast(&sp20); actor != NULL; actor = actorList_getNext(&sp20)) {
        actor_freeModelResources(actor);
    }
}

void actor_defrag(void) {
    Actor *var_v0;
    ActorMarker *temp_s0;
    s32 var_s1;
    u32 *temp_a0;

    var_s1 = 0;
    var_v0 = actorList_getAtWrappedIndex(&D_80124394);
    if (var_v0 != NULL) {
loop_1:
        temp_s0 = var_v0->marker;
        temp_a0 = temp_s0->unk4;
        if (temp_a0 != NULL) {
            temp_s0->unk4 = refPoints_defrag((UNKfunc_800DBEB0_ARG0 *) temp_a0);
        }
        var_v0 = actorList_getPrevWrapped(&D_80124394);
        var_s1 += 1;
        if ((var_v0 != NULL) && (var_s1 != 8)) {
            goto loop_1;
        }
    }
    actorList_defrag();
    actor_defragAnimCtrlList();
    actor_defragShadowData();
    actor_defragPathList();
    actor_defragGlidList();
    actor_defragLighting();
    actor_defragStorage();
    func_80107C10();
}

// Resize, allocate or (size 0) free one block of additional memory. New words are cleared.
void *actor_reallocAdditionalMem(Actor *actor, u32 index, u32 size) {
    s32 *mem;
    s32 i;
    s32 newSize;
    s32 pad;
    s32 oldSize;

    if (size != 0) {
        newSize = (size + 3) & 0x7FFFFFFC;
        if (actor->unk82[index] != 0) {
            oldSize = heap_getHandleSize(actor->unk82[index]);
            mem = heap_reallocHandle(actor->unk82[index], newSize);
            if (oldSize < newSize) {
                for (i = (newSize >> 2) - 1; i >= oldSize >> 2; i--) {
                    mem[i] = 0;
                }
            }
        } else {
            actor->unk82[index] = heap_allocHandle(4, newSize);
            mem = heap_getHandlePointer(actor->unk82[index]);
            for (i = (newSize >> 2) - 1; i >= 0; i--) {
                mem[i] = 0;
            }
        }
    } else if (actor->unk82[index] != 0) {
        heap_freeHandle(actor->unk82[index]);
        actor->unk82[index] = 0;
    }
    if (actor->unk82[index] != 0) {
        return heap_getHandlePointer(actor->unk82[index]);
    }
    return NULL;
}

//Allocate Extra Memory for Additional actor memory
u32* actor_resizeAdditionalMem(Actor* actor, u32 index, u32 size)
{
	return actor_reallocAdditionalMem(actor, index, size);
}

void* actor_getAdditionalMem(Actor* actor, u32 arg1)
{

    if (actor->unk82[arg1] != 0)
    {
        return heap_getHandlePointer(actor->unk82[arg1]);
    }
    return NULL;
}

s32 actor_getOrAllocAdditionalMem(Actor *arg0, s32 arg1, s32 arg2) {
    if (actor_getAdditionalMem(arg0, (u32) arg1) == NULL) {
        actor_resizeAdditionalMem(arg0, (u32) arg1, (u32) arg2);
    }
    return actor_getAdditionalMem(arg0, (u32) arg1);
}

void actor_callInitOnce(Actor* arg0)
{
	void (*initFunc)(Actor*);

	if (!(arg0->unk74_21))
	{
		initFunc = actor_getActorData(arg0)->init_func;
		if (initFunc != NULL)
		{
			if (arg0->unk70_3)
			{
				if (actor_hasDataFlags(arg0, 0x80080000) != 0)
				{
					actor_freeModelResources(arg0);
				}
			}
			initFunc(arg0);
			if (arg0->unk64_17) //If we are Marked for deletion
			{
				arg0->unk7C_15 = 1;
				arg0->unk7C_14 = 0;
			}
		}
		arg0->unk74_21 = 1;
	}
}

void actor_initAll(void) {
    s32 sp24;
    Actor *actor;

    player_cacheActiveState();
    for (actor = actorList_getLast(&sp24); actor != NULL; actor = actorList_getNext(&sp24)) {
        actor_callInitOnce(actor);
    }
    actor_freeDeleted();
}

int actor_isBeyondRange(Actor *actor, f32 *pos) {
    if (!actor->unk7C_14) {
        return FALSE;
    }
    if (actor->unk7C == 0) {
        return TRUE;
    }
    return ml_vec3f_distance_sq(pos, actor->position) > SQ(actor->unk7C);
}

void actor_initAndUnloadDistantOverlays(void) {
    s32 index;
    Actor *actor;
    f32 pos[3];

    actor_initAll();
    _suautobaddies_sendCutsceneEvent();
    actor_freeDeleted();
    character_getCoords(character_getActiveIndex(), pos);
    for (actor = actorList_getLast(&index); actor != NULL; actor = actorList_getNext(&index)) {
        if (actor_isBeyondRange(actor, pos) && ovl_getSyscallIndex(actor->pointerToSyscallEntry)) {
            ovl_unloadSyscall(actor->pointerToSyscallEntry);
        }
    }
}

ActorData* actor_getActorData(Actor* actor)
{
    return (*actor->pointerToSyscallEntry)();
}

int actor_isInUpdateRange(Actor* actor, f32* arg1)
{

	if (!actor->unk7C_15)
	{
		actor->unk7C_15 = 1;
		event_sendToActor(actor, EVENT_95_ACTOR_SPAWNED, 0);
		if (actor->unk64_17)
		{
			return 0;
		}
		if (actor->unk7A_5)
		{
			ovl_getSyscallIndex(actor->pointerToSyscallEntry);
		}
	}
	if (!(actor->unk7C_14))
	{
		return 0;
	}
	if (!actor->unk7C)
	{
		return 1;
	}
	if ((actor->unk7C_13) && (actor->unk7C_12))
	{
		return 1;
	}
	return position_isWithinRangeOf(actor->position, (s32)actor->unk7C, arg1);
}
