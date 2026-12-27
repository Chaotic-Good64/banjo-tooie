#define MERGE_OWN_func_800CA628
#define MERGE_OWN_func_8010FFA8
#define MERGE_OWN_func_8010FD60
#define MERGE_OWN_func_8010FD38
#include "core2/1EE92B0.h"
s32 camera_setTransform();

// Player-linked object (fields used so far).
typedef struct {
    s32 unk0;
    PlayerState *unk4;
    s32 unk8;
    void *unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    u8 unk18;
    u8 unk19;
    u8 pad1A[2];
    s32 unk1C;
    u8 unk20;
    u8 pad21[3];
    f32 unk24[3];
    f32 unk30[3];
    f32 unk3C;
} Struct_1EE92B0;
void camera_setPersistentClipOverride(s32, f32);
void camera_setClipOverrideOnce(s32, f32);
void camera_getClipPlanes(s32, f32 *, f32 *);
void camera_getTransform(s32, s32, s32);
s32 camera_newViewState(void);
s32 flag_getValue(GameFlag);
void *camera_newFloorState(Struct_1EE92B0 *);
void bacamera_free(PlayerState *);
void camera_freeFloorState(void *);
void camera_freeViewState(s32);
void *heap_alloc(s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void bacamera_resetToCurrentView(PlayerState *);
void bacamera_resetAtYaw(PlayerState *, f32);
void bacamera_resetBehindCharacter(PlayerState *);
void bacamera_getRotationToFocus(PlayerState *, f32 *, f32 *);
void ml_vec3f_copy_dupe(f32 *, f32 *);
void camera_setRotationVector(s32, f32 *);
void camera_updateFrustum(s32);
u8 camera_getFloorFogIndex(void *);
void bacamera_setPosition(PlayerState *, f32 *);
void bacamera_setRotation(PlayerState *, f32 *);
void bacamera_copyState(PlayerState *, PlayerState *);
void camera_updateViewClipDistances(s32, Struct_1EE92B0 *, s32);
void camera_setClipPlanes(s32, f32, f32);

extern f32 D_80137320[3];
extern f32 D_80137330[3];

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[8];
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
    s32 unk1C;
} Struct_1EE92B0_F9C0;

void bacamera_setCharacterInterrupt(s32, s32);
s32 bacamera_init(Struct_1EE92B0_F9C0 *, s32);
s32 _ncfixposrot_alloc(void);
void _ncfixposrot_free(s32);

void camera_setMode(s32 arg0, s32 type) {
    Struct_1EE92B0_F9C0 *obj = (Struct_1EE92B0_F9C0 *)arg0;

    if (type == obj->unk16) {
        return;
    }
    switch (obj->unk16) {
    case 1:
        break;
    case 3:
        _ncfixposrot_free(obj->unk8);
        obj->unk8 = 0;
        break;
    case 8:
        _ncpod_entrypoint_1(obj->unk14);
        obj->unk14 = 0;
        break;
    case 2:
        if (obj->unk4 != 0) {
            bacamera_setCharacterInterrupt(obj->unk4, 0);
        }
        break;
    }
    obj->unk16 = type;
    switch (type) {
    case 1:
        break;
    case 3:
        obj->unk8 = _ncfixposrot_alloc();
        break;
    case 2:
        if (obj->unk4 != 0) {
            bacamera_setCharacterInterrupt(obj->unk4, 1);
        } else {
            obj->unk4 = bacamera_init(obj, obj->unk1C);
        }
        break;
    case 8:
        obj->unk14 = _ncpod_entrypoint_0(obj->unk1C);
        break;
    }
}

s32 camera_getMode(s32 arg0) {
    return ((Struct_1EE92B0 *)arg0)->unk16;
}

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xC];
    s32 unk1C;
} Struct_1EE92B0_FAEC;

void camera_drawSelectedFloorEffect(GraphicsBuffers *arg0, s32 arg1) {
    if (((Struct_1EE92B0_FAEC *)arg1)->unkC != 0) {
        if (gcbound_isCameraSelected(((Struct_1EE92B0_FAEC *)arg1)->unk1C)) {
            camera_drawFloorEffect(arg0, ((Struct_1EE92B0_FAEC *)arg1)->unkC);
        }
    }
}

Struct_1EE92B0 *camera_new(s32 arg0, s32 arg1) {
    Struct_1EE92B0 *obj = heap_alloc(sizeof(Struct_1EE92B0));

    obj->unk0 = arg0;
    obj->unk18 = FALSE;
    obj->unk19 = FALSE;
    obj->unk20 = 0;
    obj->unk10 = camera_newViewState();
    if (flag_getValue(FLAG2_6B5_UNK)) {
        obj->unkC = camera_newFloorState(obj);
    } else {
        obj->unkC = NULL;
    }
    obj->unk1C = arg1;
    obj->unk4 = (PlayerState *)bacamera_init((Struct_1EE92B0_F9C0 *)obj, arg1);
    obj->unk8 = 0;
    obj->unk14 = 0;
    obj->unk16 = 0;
    camera_setMode((s32)obj, 1);
    return obj;
}

void camera_free(s32 arg0) {
    Struct_1EE92B0 *obj = (Struct_1EE92B0 *)arg0;

    camera_setMode((s32)obj, 1);
    if (obj->unk4 != NULL) {
        bacamera_free(obj->unk4);
    }
    if (obj->unkC != NULL) {
        camera_freeFloorState(obj->unkC);
    }
    camera_freeViewState(obj->unk10);
    heap_free(obj);
}

typedef struct {
    s32 unk0;
    PlayerState *unk4;
    s32 unk8;
    s32 unkC;
    u8 pad10[4];
    s16 unk14;
    s16 unk16;
    u8 unk18;
    u8 unk19;
} Struct_1EE92B0_FC38;

void _ncfixposrot_applyCamera(s32, Struct_1EE92B0_FC38 *);
void _ncpod_entrypoint_14(s32, Struct_1EE92B0_FC38 *);
void camShake_applyToCamera(f32 *, f32 *);
void camera_updateFloorState(s32);

void camera_update(s32 arg0) {
    f32 sp3C[3];
    f32 sp30[3];
    Struct_1EE92B0_FC38 *obj = (Struct_1EE92B0_FC38 *)arg0;
    s32 type;

    type = obj->unk16;
    if (!obj->unk18 && !obj->unk19) {
        type = 0;
    }
    switch (type) {
    case 2:
        bacamera_update(obj->unk4);
        break;
    case 3:
        _ncfixposrot_applyCamera(obj->unk8, obj);
        break;
    case 8:
        _ncpod_entrypoint_14(obj->unk14, obj);
        break;
    }
    camera_getTransform(obj->unk0, (s32)sp3C, (s32)sp30);
    camShake_applyToCamera(sp3C, sp30);
    camera_setTransform(obj->unk0, sp3C, sp30);
    if (obj->unkC != 0) {
        camera_updateFloorState(obj->unkC);
    }
}

void func_8010FD08(obj)
    Struct_1EE92B0 *obj;
{
    obj->unk19 = TRUE;
    camera_update((s32)obj);
    obj->unk19 = FALSE;
}

void func_8010FD38(Struct_1EE92B0 *obj, f32 arg1) {
    camera_setPersistentClipOverride(obj->unk10, arg1);
}

void camera_setClipOverride(Struct_1EE92B0 *obj, f32 arg1) {
    camera_setClipOverrideOnce(obj->unk10, arg1);
}

void func_8010FD88(s32 arg0)
{
    func_8010FD08(arg0);
}

void camera_setPendingPositionRotation(Struct_1EE92B0 *obj, f32 *position, f32 *rotation) {
    obj->unk20 = 0x28;
    ml_vec3f_copy(obj->unk24, position);
    ml_vec3f_copy(obj->unk30, rotation);
}

void camera_setPendingYaw(Struct_1EE92B0 *obj, f32 arg1) {
    obj->unk20 = 0x29;
    obj->unk3C = arg1;
}

void camera_setEnabled(s32 arg0, s32 arg1, s32 arg2) {
    ((Struct_1EE92B0 *)arg0)->unk18 = (arg2 == 2);
}


void camera_setPositionRotation(s32 arg0, f32 *position, f32 *rotation) {
    camera_setTransform(((Struct_1EE92B0 *)arg0)->unk0, position, rotation);
}

void camera_placeAtStartPosition(s32 arg0, s32 arg1) {
    Struct_1EE92B0 *obj = (Struct_1EE92B0 *)arg0;
    s32 state = obj->unk20;

    if (state != 0) {
        obj->unk20 = 0;
        if (obj->unk16 == 2) {
            switch (state) {
            case 0x28:
                camera_setPositionRotation((s32)obj, obj->unk24, obj->unk30);
                bacamera_resetToCurrentView(obj->unk4);
                break;
            case 0x29:
                bacamera_resetAtYaw(obj->unk4, obj->unk3C);
                break;
            }
            func_8010FD08(obj);
            return;
        }
    }
    if (!_ncstart_findStartPosition(arg1, D_80137320, D_80137330)) {
        if (obj->unk16 == 2) {
            bacamera_resetBehindCharacter(obj->unk4);
        }
        func_8010FD08(obj);
        return;
    }
    if (obj->unk16 == 2) {
        bacamera_getRotationToFocus(obj->unk4, D_80137330, D_80137320);
    }
    ml_vec3f_copy_dupe((f32 *)obj->unk0, D_80137320);
    camera_setRotationVector(obj->unk0, D_80137330);
    camera_updateFrustum(obj->unk0);
    if (obj->unk16 == 2) {
        bacamera_resetToCurrentView(obj->unk4);
        func_8010FD08(obj);
    }
}

s32 camera_getPointer(s32* arg0) {
    return *arg0;
}

void func_8010FF88(Struct_1EE92B0 *obj, f32 *arg1, f32 *arg2) {
    camera_getClipPlanes(obj->unk10, arg1, arg2);
}

s16 func_8010FFA8(Struct_1EE92B0 *obj) {
    return obj->unk16;
}

void camera_getPositionRotation(s32 arg0, s32 arg1, s32 arg2) {
    camera_getTransform(((Struct_1EE92B0 *)arg0)->unk0, arg1, arg2);
}

u8 camera_isForcedUpdate(Struct_1EE92B0 *obj) {
    return obj->unk19;
}

s32 camera_getFogIndex(s32 arg0) {
    Struct_1EE92B0 *obj = (Struct_1EE92B0 *)arg0;

    return (obj->unkC != NULL) ? camera_getFloorFogIndex(obj->unkC) : 0;
}

PlayerState *camera_getPlayerCamera(s32 arg0) {
    return ((Struct_1EE92B0 *)arg0)->unk4;
}

s32 camera_getFixPosRot(Struct_1EE92B0 *obj) {
    return obj->unk8;
}

void *camera_getPod(s32 arg0) {
    if (((Struct_1EE92B0 *)arg0)->unk14 != 0) {
        return _ncpod_entrypoint_2(((Struct_1EE92B0 *)arg0)->unk14);
    }
    return NULL;
}

s32 camera_getCollisionCache(Struct_1EE92B0 *obj) {
    return obj->unk10;
}

typedef struct {
    s32 unk0;
    void *unk4;
    u8 pad8[4];
    void *unkC;
    void *unk10;
} Struct_80110068;

void *bacamera_defrag(void *, void *);
void *camera_defragFloorState(void *, void *);
void *camera_defragViewState(void *);

Struct_80110068 *camera_defrag(Struct_80110068 *arg0, s32 arg1) {
    Struct_80110068 *s = defrag(arg0);

    s->unk0 = arg1;
    if (s->unk4 != NULL) {
        s->unk4 = bacamera_defrag(s->unk4, s);
    }
    if (s->unkC != NULL) {
        s->unkC = camera_defragFloorState(s->unkC, s);
    }
    if (s->unk10 != NULL) {
        s->unk10 = camera_defragViewState(s->unk10);
    }
    return s;
}

void camera_copyState(s32 arg0, s32 arg1) {
    f32 position[3];
    f32 rotation[3];

    if (arg0 != arg1) {
        camera_copy((void *)((Struct_1EE92B0 *)arg0)->unk0, (void *)((Struct_1EE92B0 *)arg1)->unk0);
        if (((Struct_1EE92B0 *)arg0)->unk4 != NULL) {
            camera_getPositionRotation(arg1, (s32)position, (s32)rotation);
            bacamera_setPosition(((Struct_1EE92B0 *)arg0)->unk4, position);
            bacamera_setRotation(((Struct_1EE92B0 *)arg0)->unk4, rotation);
            bacamera_copyState(((Struct_1EE92B0 *)arg0)->unk4, ((Struct_1EE92B0 *)arg1)->unk4);
        }
    }
}

void camera_updateClipPlanes(s32 arg0) {
    f32 near;
    f32 far;

    camera_updateViewClipDistances(((Struct_1EE92B0 *)arg0)->unk10, (Struct_1EE92B0 *)arg0, ((Struct_1EE92B0 *)arg0)->unk1C);
    camera_getClipPlanes(((Struct_1EE92B0 *)arg0)->unk10, &near, &far);
    camera_setClipPlanes(((Struct_1EE92B0 *)arg0)->unk0, near, far);
}
