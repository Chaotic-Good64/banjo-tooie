#include "core2/1EDC7B0.h"

void func_80102EC0(s32 arg0) 
{
}
int actor_isWithinRegion(Actor *arg0, f32 *arg1) {
    s32 var_v0;
    u32 temp_a3;
    u32 temp_v1;

    temp_v1 = (*(u32 *)((s8 *)(arg0) + 0x70));
    temp_a3 = temp_v1 >> 0x19;
    return (temp_a3 == 0) || ((gcbound_findPointInRegion(arg1, temp_a3 - 1, ((u32) (temp_v1 << 0x16) >> 0x1A) - 1) + 1) != 0);
}

typedef struct {
    u8 pad0[0x74];
    u32 pad_31 : 13;
    u32 flag : 1;
    u32 pad_17 : 18;
} Struct_80102F14;

s32 func_80102F14(Actor *this) {
    if (((Struct_80102F14 *) this)->flag) {
        return TRUE;
    }
    ((Struct_80102F14 *) this)->flag = TRUE;
    return FALSE;
}

typedef struct {
    u8 pad0[0x78];
    u32 pad_31 : 13;
    u32 flag : 1;
    u32 pad_17 : 18;
} Struct_80102F44;

s32 actor_isRepeatedUpdate(Actor *this) {
    if (((Struct_80102F44 *) this)->flag) {
        return TRUE;
    }
    ((Struct_80102F44 *) this)->flag = TRUE;
    return FALSE;
}

s32 actor_hasDataFlags(Actor* arg0, s32 arg1)
{
	return actorData_hasFlags(actor_getActorData(arg0), arg1);
}

s32 actorData_hasFlags(ActorData* arg0, s32 arg1)
{
	s32 var_v0;
	s32 returnValue;

	if (arg1 & 0x80000000)
	{
		var_v0 = arg0->unk3Cw;
	}
	else
	{
		var_v0 = arg0->unk24w;
	}
	if (var_v0 & 0x7FFFFFFF & arg1)
	{
		returnValue = 1;
	}
	else
	{
		returnValue = 0;
	}
	return returnValue;
}

void actor_setScale(Actor *arg0, f32 arg1) {
    arg0->scale = arg1;
}

typedef struct {
    u8 pad0[0x77];
    u8 unk77_7 : 2;
    u8 unk77_5 : 1;
    u8 unk77_4 : 5;
} Struct_80102FE8;

void func_80102FE8(Actor *this, s32 arg1) {
    if (arg1)
        ((Struct_80102FE8 *) this)->unk77_5 = 1;
    else
        ((Struct_80102FE8 *) this)->unk77_5 = 0;
}


void actor_updateMarkerTransform(Actor *arg0) {
    actorMarker_updateTransform(arg0->position, arg0->marker, arg0->rotation, arg0);
}

void _chbadshad_updateShadow(Actor *, f32 *, f32);

void actor_updateShadow(Actor *arg0) {
    Actor *other;
    ActorData *data;

    if (arg0->unk74_20) {
        if (arg0->unk7C_12) {
            data = actor_getActorData(arg0);
            _chbadshad_updateShadow(arg0, arg0->position, arg0->scale * data->unk1C);
            return;
        }
        if (arg0->unk40 != NULL) {
            other = actorList_getFromMarker(arg0->unk40);
            if (other->unk7C_12 || !other->unk64_16) {
                data = actor_getActorData(arg0);
                _chbadshad_updateShadow(arg0, arg0->position, arg0->scale * data->unk1C);
            }
        }
    }
}

typedef struct {
    u8 pad0[0x7E];
    u8 unk7E_7 : 1;
    u8 unk7E_6 : 1;
    u8 unk7E_5 : 6;
} Struct_80103110;

void func_80103110(Actor *this, u32 arg1) {
    if (arg1)
        ((Struct_80103110 *) this)->unk7E_6 = 1;
    else
        ((Struct_80103110 *) this)->unk7E_6 = 0;
}
