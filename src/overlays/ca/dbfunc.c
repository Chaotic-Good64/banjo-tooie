#include "common.h"


s32 cadbfunc_getPositionPointer(void) {
    s32 temp_v0;

    temp_v0 = cadbmgr_getCurrentNodeType();
    switch (temp_v0) {
    case 3:
        return cadbmgr_getCurrentNodeData();
    case 1:
        return cadbmgr_getCurrentNodeData();
    case 2:
        return cadbmgr_getCurrentNodeData();
    case 5:
        return cadbmgr_getCurrentNodeData();
    case 6:
        return cadbmgr_getCurrentNodeData();
    case 8:
        return cadbmgr_getCurrentNodeData();
    default:
        return 0;
    }
}


s32 cadbfunc_getPosition(s32 arg0) {
    s32 temp_v0;

    temp_v0 = cadbfunc_getPositionPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    ml_vec3f_copy(arg0, temp_v0);
    return 1;
}


s32 cadbfunc_setPosition(s32 arg0) {
    s32 temp_v0;

    temp_v0 = cadbfunc_getPositionPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    ml_vec3f_copy(temp_v0, arg0);
    return 1;
}


s32 cadbfunc_getRotationPointer(void) {
    s32 temp_v0;

    temp_v0 = cadbmgr_getCurrentNodeType();
    switch (temp_v0) {                              /* irregular */
    case 2:
        return cadbmgr_getCurrentNodeData() + 0xC;
    case 5:
        return cadbmgr_getCurrentNodeData() + 0xC;
    case 6:
        return cadbmgr_getCurrentNodeData() + 0xC;
    case 8:
        return cadbmgr_getCurrentNodeData() + 0xC;
    default:
        return 0;
    }
}


s32 cadbfunc_getRotation(s32 arg0) {
    s32 temp_v0;

    temp_v0 = cadbfunc_getRotationPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    ml_vec3f_copy(arg0, temp_v0);
    return 1;
}


s32 cadbfunc_setRotation(s32 arg0) {
    s32 temp_v0;

    temp_v0 = cadbfunc_getRotationPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    ml_vec3f_copy(temp_v0, arg0);
    return 1;
}


s32 cadbfunc_getFocusTargetPointer(void) {
    s32 temp_v0;

    temp_v0 = cadbmgr_getCurrentNodeType();
    switch (temp_v0) {                              /* irregular */
    case 1:
        return cadbmgr_getCurrentNodeData() + 0x1C;
    case 3:
        return cadbmgr_getCurrentNodeData() + 0x24;
    default:
        return 0;
    }
}


s32 cadbfunc_getFocusTarget(s32 arg0) {
    s32 temp_v0;

    temp_v0 = cadbfunc_getFocusTargetPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    ml_vec3f_copy(arg0, temp_v0);
    return 1;
}


s32 cadbfunc_setFocusTarget(s32 arg0) {
    s32 temp_v0;

    temp_v0 = cadbfunc_getFocusTargetPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    ml_vec3f_copy(temp_v0, arg0);
    return 1;
}


s32 cadbfunc_getSpringStrengthPointer(void) {
    s32 temp_v0;

    temp_v0 = cadbmgr_getCurrentNodeType();
    switch (temp_v0) {                              /* irregular */
    case 1:
        return cadbmgr_getCurrentNodeData() + 0xC;
    case 3:
        return cadbmgr_getCurrentNodeData() + 0xC;
    default:
        return 0;
    }
}

typedef struct {
    f32 unk0;
    f32 unk4;
} Struct_ca_dbfunc_cadbfunc_entrypoint_6_temp_v0;

typedef struct {
    f32 unk0;
} Struct_ca_dbfunc_cadbfunc_entrypoint_10_temp_v0;

typedef struct {
    s16 unk0;
} Struct_ca_dbfunc_cadbfunc_entrypoint_16_temp_v0;

typedef struct {
    s32 unk0;
} Struct_ca_dbfunc_cadbfunc_entrypoint_35_temp_v0;

s32 cadbfunc_getSpringStrength(f32 *arg0, f32 *arg1) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_6_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getSpringStrengthPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    *arg0 = temp_v0->unk0;
    *arg1 = temp_v0->unk4;
    return 1;
}

s32 cadbfunc_setSpringStrength(f32 arg0, f32 arg1) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_6_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getSpringStrengthPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->unk0 = arg0;
    temp_v0->unk4 = arg1;
    return 1;
}


s32 func_808003EC_cadbfunc(void) {
    s32 temp_v0;

    temp_v0 = cadbmgr_getCurrentNodeType();
    switch (temp_v0) {                              /* irregular */
    case 1:
        return cadbmgr_getCurrentNodeData() + 0x14;
    case 3:
        return cadbmgr_getCurrentNodeData() + 0x14;
    default:
        return 0;
    }
}

s32 cadbfunc_entrypoint_8(f32 *arg0, f32 *arg1) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_6_temp_v0 *temp_v0;

    temp_v0 = func_808003EC_cadbfunc();
    if (temp_v0 == 0) {
        return 0;
    }
    *arg0 = temp_v0->unk0;
    *arg1 = temp_v0->unk4;
    return 1;
}

s32 cadbfunc_entrypoint_9(f32 arg0, f32 arg1) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_6_temp_v0 *temp_v0;

    temp_v0 = func_808003EC_cadbfunc();
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->unk0 = arg0;
    temp_v0->unk4 = arg1;
    return 1;
}


s32 cadbfunc_getSpeedPointer(void) {
    s32 temp_v0;

    temp_v0 = cadbmgr_getCurrentNodeType();
    switch (temp_v0) {                              /* irregular */
    case 5:
        return cadbmgr_getCurrentNodeData() + 0x18;
    case 6:
        return cadbmgr_getCurrentNodeData() + 0x1C;
    default:
        return 0;
    }
}

s32 cadbfunc_getSpeed(f32 *arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_10_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getSpeedPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    *arg0 = temp_v0->unk0;
    return 1;
}

s32 cadbfunc_setSpeed(f32 arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_10_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getSpeedPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->unk0 = arg0;
    return 1;
}


s32 cadbfunc_getFovPointer(void) {
    s32 temp_v0;

    temp_v0 = cadbmgr_getCurrentNodeType();
    switch (temp_v0) {                              /* irregular */
    case 5:
        return cadbmgr_getCurrentNodeData() + 0x1C;
    case 6:
        return cadbmgr_getCurrentNodeData() + 0x20;
    case 8:
        return cadbmgr_getCurrentNodeData() + 0x1C;
    default:
        return 0;
    }
}

s32 cadbfunc_getFov(f32 *arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_10_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getFovPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    *arg0 = temp_v0->unk0;
    return 1;
}

s32 cadbfunc_setFov(f32 arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_10_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getFovPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->unk0 = arg0;
    return 1;
}


s32 cadbfunc_getZoomPointer(void) {
    s32 temp_v0;

    temp_v0 = cadbmgr_getCurrentNodeType();
    switch (temp_v0) {                              /* irregular */
    case 5:
        return cadbmgr_getCurrentNodeData() + 0x20;
    case 6:
        return cadbmgr_getCurrentNodeData() + 0x24;
    case 8:
        return cadbmgr_getCurrentNodeData() + 0x20;
    default:
        return 0;
    }
}

s32 cadbfunc_getZoom(f32 *arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_10_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getZoomPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    *arg0 = temp_v0->unk0;
    return 1;
}

s32 cadbfunc_setZoom(f32 arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_10_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getZoomPointer();
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->unk0 = arg0;
    return 1;
}


s32 cadbfunc_getNextNodePointer(void) {
    s32 temp_v0;

    temp_v0 = cadbmgr_getCurrentNodeType();
    switch (temp_v0) {                              /* irregular */
    case 5:
        return cadbmgr_getCurrentNodeData() + 0x28;
    case 6:
        return cadbmgr_getCurrentNodeData() + 0x30;
    case 8:
        return cadbmgr_getCurrentNodeData() + 0x2C;
    default:
        return 0;
    }
}

s32 cadbfunc_getNextNode(s16 *arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_16_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getNextNodePointer();
    if (temp_v0 == 0) {
        return 0;
    }
    *arg0 = temp_v0->unk0;
    return 1;
}

s32 cadbfunc_setNextNode(s16 arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_16_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getNextNodePointer();
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->unk0 = arg0;
    return 1;
}


s32 cadbfunc_getMinDistancePointer(void) {
    s32 temp_v0;

    temp_v0 = cadbmgr_getCurrentNodeType();
    switch (temp_v0) {                              /* irregular */
    case 3:
        return cadbmgr_getCurrentNodeData() + 0x1C;
    case 6:
        return cadbmgr_getCurrentNodeData() + 0x18;
    default:
        return 0;
    }
}

s32 cadbfunc_getMinDistance(f32 *arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_10_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getMinDistancePointer();
    if (temp_v0 == 0) {
        return 0;
    }
    *arg0 = temp_v0->unk0;
    return 1;
}

s32 cadbfunc_setMinDistance(f32 arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_10_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getMinDistancePointer();
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->unk0 = arg0;
    return 1;
}


s32 cadbfunc_getMaxDistancePointer(void) {
    if (cadbmgr_getCurrentNodeType() == 3) {
        return cadbmgr_getCurrentNodeData() + 0x20;
    }
    return 0;
}

s32 cadbfunc_getMaxDistance(f32 *arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_10_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getMaxDistancePointer();
    if (temp_v0 == 0) {
        return 0;
    }
    *arg0 = temp_v0->unk0;
    return 1;
}

s32 cadbfunc_setMaxDistance(f32 arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_10_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getMaxDistancePointer();
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->unk0 = arg0;
    return 1;
}


s32 func_80800A1C_cadbfunc(void) {
    if (cadbmgr_getCurrentNodeType() == 4) {
        return cadbmgr_getCurrentNodeData();
    }
    return 0;
}

s32 cadbfunc_entrypoint_22(s32 *arg0) {
    s32 *temp_v0;

    temp_v0 = func_80800A1C_cadbfunc();
    if (temp_v0 == NULL) {
        return 0;
    }
    *arg0 = *temp_v0;
    return 1;
}

s32 cadbfunc_entrypoint_23(s32 arg0) {
    s32 *temp_v0;

    temp_v0 = func_80800A1C_cadbfunc();
    if (temp_v0 == NULL) {
        return 0;
    }
    *temp_v0 = arg0;
    return 1;
}


s32 func_80800AD8_cadbfunc(void) {
    s32 temp_v0;

    temp_v0 = cadbmgr_getCurrentNodeType();
    switch (temp_v0) {                              /* irregular */
    case 4:
        return cadbmgr_getCurrentNodeData() + 8;
    case 6:
        return cadbmgr_getCurrentNodeData() + 0x2C;
    case 7:
        return cadbmgr_getCurrentNodeData();
    case 8:
        return cadbmgr_getCurrentNodeData() + 0x28;
    default:
        return 0;
    }
}


s32 cadbfunc_entrypoint_24(s32 *arg0) {
    s32 *temp_v0;

    temp_v0 = func_80800AD8_cadbfunc();
    if (temp_v0 == NULL) {
        return 0;
    }
    *arg0 = *temp_v0;
    return 1;
}


s32 cadbfunc_entrypoint_25(s32 arg0) {
    s32 *temp_v0;

    temp_v0 = func_80800AD8_cadbfunc();
    if (temp_v0 == NULL) {
        return 0;
    }
    *temp_v0 = arg0;
    return 1;
}


s32 func_80800BE0_cadbfunc(void) {
    if (cadbmgr_getCurrentNodeType() == 4) {
        return cadbmgr_getCurrentNodeData() + 0xC;
    }
    return 0;
}

s32 cadbfunc_entrypoint_26(s32 *arg0) {
    s32 *temp_v0;

    temp_v0 = func_80800BE0_cadbfunc();
    if (temp_v0 == NULL) {
        return 0;
    }
    *arg0 = *temp_v0;
    return 1;
}

s32 cadbfunc_entrypoint_27(s32 arg0) {
    s32 *temp_v0;

    temp_v0 = func_80800BE0_cadbfunc();
    if (temp_v0 == NULL) {
        return 0;
    }
    *temp_v0 = arg0;
    return 1;
}


s32 cadbfunc_getFlagsPointer(void) {
    s32 temp_v0;

    temp_v0 = cadbmgr_getCurrentNodeType();
    switch (temp_v0) {
    case 4:
        return cadbmgr_getCurrentNodeData() + 4;
    case 3:
        return cadbmgr_getCurrentNodeData() + 0x30;
    case 1:
        return cadbmgr_getCurrentNodeData() + 0x28;
    case 5:
        return cadbmgr_getCurrentNodeData() + 0x24;
    case 6:
        return cadbmgr_getCurrentNodeData() + 0x28;
    case 8:
        return cadbmgr_getCurrentNodeData() + 0x24;
    default:
        return 0;
    }
}


s32 cadbfunc_setFlag(s32 arg0, s32 arg1) {
    s32 *temp_v0;

    temp_v0 = cadbfunc_getFlagsPointer();
    if (temp_v0 == NULL) {
        return 0;
    }
    if (arg1 != 0) {
        *temp_v0 |= arg0;
    } else {
        *temp_v0 &= ~arg0;
    }
    return 1;
}

s32 cadbfunc_getFlag(s32 arg0, s32 *arg1) {
    s32 *temp_v0;

    temp_v0 = cadbfunc_getFlagsPointer();
    if (temp_v0 == NULL) {
        return 0;
    }
    *arg1 = (*temp_v0 & arg0) ? 1 : 0;
    return 1;
}


s32 cadbfunc_getFlags(s32 *arg0) {
    s32 *temp_v0;

    temp_v0 = cadbfunc_getFlagsPointer();
    if (temp_v0 == NULL) {
        return 0;
    }
    *arg0 = *temp_v0;
    return 1;
}


s32 cadbfunc_setFlags(s32 arg0) {
    s32 *temp_v0;

    temp_v0 = cadbfunc_getFlagsPointer();
    if (temp_v0 == NULL) {
        return 0;
    }
    *temp_v0 = arg0;
    return 1;
}


s32 func_80800E80_cadbfunc(void) {
    if (cadbmgr_getCurrentNodeType() == 4) {
        return cadbmgr_getCurrentNodeData() + 0x10;
    }
    return 0;
}

s32 cadbfunc_entrypoint_32(f32 *arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_10_temp_v0 *temp_v0;

    temp_v0 = func_80800E80_cadbfunc();
    if (temp_v0 == 0) {
        return 0;
    }
    *arg0 = temp_v0->unk0;
    return 1;
}

s32 cadbfunc_entrypoint_33(f32 arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_10_temp_v0 *temp_v0;

    temp_v0 = func_80800E80_cadbfunc();
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->unk0 = arg0;
    return 1;
}


s32 cadbfunc_getCameraDistancePointer(void) {
    if (cadbmgr_getCurrentNodeType() == 4) {
        return cadbmgr_getCurrentNodeData() + 0x14;
    }
    return 0;
}

s32 cadbfunc_getCameraDistance(s32 *arg0) {
    s32 *temp_v0;

    temp_v0 = cadbfunc_getCameraDistancePointer();
    if (temp_v0 == NULL) {
        return 0;
    }
    *arg0 = *temp_v0;
    return 1;
}

s32 cadbfunc_setCameraDistance(s32 arg0) {
    Struct_ca_dbfunc_cadbfunc_entrypoint_35_temp_v0 *temp_v0;

    temp_v0 = cadbfunc_getCameraDistancePointer();
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->unk0 = arg0;
    return 1;
}
