#include "core2/1E9F060.h"
#include "gameflags.h"


//Some of this file pulled from code_94780.c from BK
extern f32 D_801258AC;
extern struct {
    f32 unk0;
    f32 unk4;
    u8 rgb[3];
    u8 unkB[3];
    u8 unkE[3];
    u8 unk11;
}D_8012AA20;


void collisions_setColorFade(s32, s32, s32, f32);
void collisions_applyColor(void);

/* ground-probe result (BK struct86s) */
typedef struct {
    f32 unk0[3]; /* surface normal */
    f32 unkC;    /* hit height */
    s32 flags;
    s16 unk14;
    s32 unk18;
} GroundHit;
extern f32 D_8011A890[3];
s32 collision_getLastProviderId(void);
void collisions_setGroundHitValues(UNKfunc_800C68A0_ARG0 *, f32, s32, s32, f32 *, s32, void *);


void func_800C5770(void) {
}

void collisions_resetColor(void) {
    D_8012AA20.unk11 = 0;
    D_8012AA20.unk0 = D_8012AA20.unk4 = 0.0f;
    D_8012AA20.unkE[0] = D_8012AA20.unkE[1] = D_8012AA20.unkE[2] = 0xFF;
    D_8012AA20.unkB[0] = D_8012AA20.unkB[1] = D_8012AA20.unkB[2] = 0xFF;
    D_8012AA20.rgb[0] = D_8012AA20.rgb[1] = D_8012AA20.rgb[2] = 0xFF;
}

void collisions_applyColor(void) {
    mapModel_setColor(D_8012AA20.rgb[0], D_8012AA20.rgb[1], D_8012AA20.rgb[2]);
}

void collisions_updateColorFade(void) {
    s32 i;

    if (D_8012AA20.unk11 != 0) {
        D_8012AA20.unk0 = ml_max_f(0.0f, D_8012AA20.unk0 - time_getDelta());
        for (i = 0; i < 3; i++) {
            D_8012AA20.rgb[i] = ml_map_f(D_8012AA20.unk0, D_8012AA20.unk4, 0.0f, D_8012AA20.unkE[i], D_8012AA20.unkB[i]);
        }
        collisions_applyColor();
        if (D_8012AA20.unk0 == 0.0f) {
            D_8012AA20.unk11 = 0;
        }
    }
}

void collisions_setColorFade(s32 red, s32 blue, s32 green, f32 arg3) {
    if (arg3 != 0.0f) {
        D_8012AA20.unk11 = 1;
        D_8012AA20.unk0 = arg3;
        D_8012AA20.unk4 = arg3;
        D_8012AA20.unkB[0] = red;
        D_8012AA20.unkB[1] = blue;
        D_8012AA20.unkB[2] = green;
        D_8012AA20.unkE[0] = D_8012AA20.rgb[0];
        D_8012AA20.unkE[1] = D_8012AA20.rgb[1];
        D_8012AA20.unkE[2] = D_8012AA20.rgb[2];
        return;
    }
    else {
        D_8012AA20.unk11 = 0;
        D_8012AA20.rgb[0] = red;
        D_8012AA20.rgb[1] = blue;
        D_8012AA20.rgb[2] = green;
        collisions_applyColor();
    }
}

void collisions_setColor(s32 arg0, s32 arg1, s32 arg2) {
    collisions_setColorFade(arg0, arg1, arg2, 0.0f);
}

s32 collisions_setGroundState(UNKfunc_800C68A0_ARG0 *arg0, s32 arg1) {
    if (arg1 == 1) {
        arg0->unk93 = 5;
    }
    if (arg1 == 4) {
        arg0->unk92 = 1;
    }
    arg0->unk94 = arg1;
}

extern f32 D_801258A0;
extern f32 D_801258A4;
extern f32 D_801258A8;

typedef struct {
    s32 unk0;
    s16 unk4[4];
    s32 unkC;
    s16 unk10[4];
} Struct_1E9F060_5A38;

UNKfunc_800C68A0_ARG0 *collisions_newGroundState(void) {
    UNKfunc_800C68A0_ARG0 *this;
    s32 i;
    s32 j;

    this = heap_alloc(sizeof(UNKfunc_800C68A0_ARG0));
    ml_vec3f_clear(this->unk4C);
    ml_vec3f_clear(this->unk58);
    for (i = 0; i < 3; i++) {
        ml_vec3f_clear(this->unk1C[i]);
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            this->unk40[i][j] = 0xFF;
        }
    }
    for (i = 0; i < 3; i++) {
        ((Struct_1E9F060_5A38 *)this)->unk4[i] = 0;
        ((Struct_1E9F060_5A38 *)this)->unk10[i] = 0;
    }
    ((Struct_1E9F060_5A38 *)this)->unk4[3] = ((Struct_1E9F060_5A38 *)this)->unk10[3] = 0;
    this->unk18 = 0;
    this->unkC = 0;
    ml_vec3f_assign_value(this->unk64, 0.0f, 1.0f, 0.0f);
    this->unk70 = D_801258A0;
    this->unk7C = 0;
    this->unk8C = 0;
    this->unk74 = D_801258A4;
    this->unk78 = 100.0f;
    this->unk80 = 0;
    this->unk8E = this->unk90 = 0;
    this->unk8F = this->unk91 = 0;
    this->unk84 = 0;
    this->unk0 = 0;
    this->unk88 = 0x1F00;
    this->unk95 = 0;
    this->unk9C = 0;
    this->unk94 = 0;
    collisions_setGroundState(this, 1);
    return this;
}

void collisions_resetGroundState(UNKfunc_800C68A0_ARG0* arg0)
{
	collisions_setGroundState(arg0, 1);
}

void collisions_freeGroundState(UNKfunc_800C68A0_ARG0* arg0)
{
    heap_free(arg0);
}
void* collisions_defragGroundState(UNKfunc_800C68A0_ARG0* arg0)
{
    return defrag(arg0);
}
void *collisions_findGround(f32 *arg0, f32 arg1, f32 arg2, u32 arg3, void *arg4) {
    f32 sp34[3];
    f32 sp28[3];
    s32 *sp24;

    ml_vec3f_copy(sp34, arg0);
    sp34[1] = sp34[1] + arg1;
    ml_vec3f_copy(sp28, arg0);
    sp28[1] = sp28[1] + arg2;
    if (arg3 == 0x1F00) {
        sp24 = (s32 *)mapModel_checkFloorCollision(sp34, sp28, ((GroundHit *)arg4)->unk0, arg3);
    } else {
        sp24 = (s32 *)collision_findLineHit(sp34, sp28, ((GroundHit *)arg4)->unk0, arg3);
    }
    if (sp24 != NULL) {
        ((GroundHit *)arg4)->flags = sp24[2];
        ((GroundHit *)arg4)->unk14 = 0;
    } else {
        ((GroundHit *)arg4)->flags = 0;
        ((GroundHit *)arg4)->unk14 = 0;
    }
    ((GroundHit *)arg4)->unkC = sp28[1];
    ((GroundHit *)arg4)->unk18 = collision_getLastProviderId();
    return sp24;
}

void* collisions_findGroundInSteps(f32* this, f32 arg1, f32 arg2, u32 arg3, void* arg4) {
    void* phi_v1;

    if (mlAbsF(arg2 - arg1) > 500.0f) {
        if (arg1 < arg2) {
            phi_v1 = collisions_findGround(this, arg1, arg1 + 500.0f, arg3, arg4);
            if (phi_v1 == NULL) {
                phi_v1 = collisions_findGround(this, arg1 + 500.0f - 1.0f, arg2, arg3, arg4);
            }
        }
        else {
            phi_v1 = collisions_findGround(this, arg1, arg1 - 500.0f, arg3, arg4);
            if (phi_v1 == NULL) {
                phi_v1 = collisions_findGround(this, arg1 - 500.0f + 1.0f, arg2, arg3, arg4);
            }
        }
    }
    else {
        phi_v1 = collisions_findGround(this, arg1, arg2, arg3, arg4);
    }
    return phi_v1;
}

s32 collisions_getGroundState(UNKfunc_800C68A0_ARG0 *this) {
    f32 temp_f0;
    f32 temp_f2;

    if (this->unk8F == 0) {
        return 2;
    }
    if ((this->unk8F != 0) && (this->unk8E == 0)) {
        return 4;
    }
    temp_f0 = this->unk74;
    if (temp_f0 < this->unk4C[1]) {
        return 2;
    }
    temp_f2 = temp_f0 - this->unk70;
    if (temp_f2 < -20.0f) {
        return 2;
    }
    if (temp_f2 > 100.0f) {
        return 4;
    }
    return 3;
}


void collisions_setGroundHitValues(UNKfunc_800C68A0_ARG0 *arg0, f32 arg1, s32 arg2, s32 arg3, f32 *arg4, s32 arg5, void *arg6) {
    if (arg6 != NULL) {
        collision_getTrianglePositions(arg0->unk1C[0]);
        collision_getTriangleColors(arg0->unk40[0]);
        collision_copyTriangle(&arg0->unk4, arg6);
    }
    arg0->unk8E = 1;
    arg0->unk7C = arg2;
    arg0->unk8C = (s16) arg3;
    arg0->unk70 = arg1;
    arg0->unk0 = arg5;
    ml_vec3f_copy(arg0->unk64, arg4);
}

void collisions_setGroundHit(UNKfunc_800C68A0_ARG0 *this, GroundHit *arg1, void *arg2) {
    collisions_setGroundHitValues(this, arg1->unkC, arg1->flags, arg1->unk14, arg1->unk0, arg1->unk18, arg2);
}

void collisions_clearGroundHit(UNKfunc_800C68A0_ARG0 *this) {
    collisions_setGroundHitValues(this, -18000.0f, 0, 0, D_8011A890, 0, 0);
}

// The collision triangle that a probe found.
typedef struct {
    u8 pad0[8];
    u32 flags;
} Struct_1E9F060_Triangle;

// Sets the water height.
void collisions_setWaterHeight(UNKfunc_800C68A0_ARG0 *this, f32 height, void *arg2) {
    Struct_1E9F060_Triangle *triangle = arg2;

    if (this->unk9C) {
        height = this->unk98;
    }
    if (triangle != NULL) {
        collision_copyTriangle(&this->unk10, triangle);
    }
    if (triangle != NULL) {
        this->unk80 = triangle->flags;
    }
    this->unk8F = 1;
    this->unk74 = height;
}

void collisions_clearWaterHeight(UNKfunc_800C68A0_ARG0 *arg0) {
    collisions_setWaterHeight(arg0, -19000.0f, NULL);
}

void collisions_checkGroundAndWater(UNKfunc_800C68A0_ARG0 *this) {
    f32 top;
    GroundHit hit;
    Struct_1E9F060_Triangle *triangle;
    f32 position[3];
    f32 height;
    s32 inWater;

    inWater = FALSE;
    ml_vec3f_copy(position, this->unk4C);
    top = this->unk78;
    if (flag_getValue(FLAG2_6B5_UNK)) {
        triangle = collisions_findGroundInSteps(position, ml_max_f(this->unk58[1] - this->unk4C[1], 150.0f) + 10.0f, -5.0f, this->unk88, &hit);
        if (triangle != NULL || this->unk9C) {
            collisions_setWaterHeight(this, hit.unkC, triangle);
            inWater = TRUE;
        }
    }
    triangle = collisions_findGroundInSteps(position, top, -1300.0f, this->unk84, &hit);
    if (triangle == NULL) {
        collisions_clearGroundHit(this);
        if (!inWater) {
            collisions_clearWaterHeight(this);
        } else if (this->unk4C[1] < this->unk74) {
            collisions_setGroundState(this, 3);
        }
    } else if (triangle->flags & 0x20020) {
        collisions_setWaterHeight(this, hit.unkC, triangle);
        if (this->unk70 < this->unk74 && this->unk4C[1] < this->unk74) {
            collisions_setGroundState(this, 3);
        }
        triangle = collisions_findGroundInSteps(position, top, -450.0f, this->unk84 | 0x20020, &hit);
        if (triangle == NULL) {
            collisions_clearGroundHit(this);
        } else if (hit.unk0[1] >= 0.0f) {
            collisions_setGroundHit(this, &hit, triangle);
        }
    } else if (hit.unk0[1] < 0.0f && !(triangle->flags & 0x10000)) {
        height = hit.unkC - position[1];
        triangle = collisions_findGroundInSteps(position, height - 1.0f, height - D_801258A8, this->unk84 | 0x20020, &hit);
        if (triangle != NULL) {
            collisions_setGroundHit(this, &hit, triangle);
        } else {
            collisions_clearGroundHit(this);
        }
    } else {
        collisions_setGroundHit(this, &hit, triangle);
        if (inWater) {
            collisions_setGroundState(this, 3);
        } else {
            collisions_clearWaterHeight(this);
        }
    }
}

void collisions_updateGround(UNKfunc_800C68A0_ARG0 *this) {
    GroundHit sp44;
    f32 *temp_v0;
    s32 temp_v0_3;
    f32 sp30[3];
    f32 temp_f0;

    ml_vec3f_copy(sp30, this->unk4C);
    temp_v0 = collisions_findGroundInSteps(sp30, this->unk78, -1300.0f, this->unk84 | 0x20020, &sp44);
    if ((temp_v0 != NULL) && (sp44.unk0[1] >= 0.0f)) {
        collisions_setGroundHit(this, &sp44, temp_v0);
    }
    temp_f0 = this->unk74 - sp30[1];
    temp_v0 = collisions_findGroundInSteps(sp30, temp_f0 + 50.0f, temp_f0 - 50.0f, this->unk88, &sp44);
    if ((temp_v0 != NULL) || (this->unk9C != 0)) {
        collisions_setWaterHeight(this, sp44.unkC, temp_v0);
    }
    temp_v0_3 = collisions_getGroundState(this);
    if (temp_v0_3 != 3) {
        collisions_setGroundState(this, temp_v0_3);
    }
}

void collisions_updateGroundWhileFalling(UNKfunc_800C68A0_ARG0 *this) {
    GroundHit hit;
    s32 falling;
    Struct_1E9F060_Triangle *triangle;
    s32 oddFrame;
    s32 state;
    f32 position[3];
    f32 height;

    ml_vec3f_copy(position, this->unk4C);
    falling = (this->unk4C[1] - this->unk70 > 120.0f) ? TRUE : FALSE;
    oddFrame = main_getFrameCountBits(1);
    if (!falling || oddFrame) {
        if (falling) {
            this->unk8F = this->unk91;
        }
        triangle = collisions_findGroundInSteps(position, this->unk78, -390.0f, this->unk84 | 0x20020, &hit);
        if (triangle != NULL) {
            if (hit.unk0[1] >= 0.0f) {
                collisions_setGroundHit(this, &hit, triangle);
            }
        } else {
            collisions_clearGroundHit(this);
        }
    }
    if (!falling || !oddFrame) {
        if (falling) {
            this->unk8E = this->unk90;
        }
        height = this->unk74 - position[1];
        triangle = collisions_findGroundInSteps(position, height + 140.0f, height - 140.0f, this->unk88, &hit);
        if (triangle != NULL || this->unk9C) {
            collisions_setWaterHeight(this, hit.unkC, triangle);
            this->unk92 = 1;
        } else if (this->unk92) {
            this->unk92 = 0;
            this->unk8F = 1;
        }
    }
    state = collisions_getGroundState(this);
    if (state != 4) {
        collisions_setGroundState(this, state);
    }
}

void collisions_updateGroundState(UNKfunc_800C68A0_ARG0* arg0) {
    GroundHit hit;
    f32* temp_v0;

    arg0->unk90 = arg0->unk8E;
    arg0->unk91 = arg0->unk8F;
    arg0->unk8F = 0U;
    arg0->unk8E = 0U;

    if (((arg0->unk94 & 0xFF) == 1) || (arg0->unk93))
    {
        arg0->unk93--;
        temp_v0 = collisions_findGround(arg0->unk4C, -100.0f, 7000.0f, arg0->unk88, &hit);
        if (temp_v0 != NULL)
        {
            collisions_setWaterHeight(arg0, hit.unkC, temp_v0);
        }
        if (temp_v0 != NULL)
        {
            temp_v0 = collisions_setGroundState(arg0, 3);
        }
        else
        {
            temp_v0 = collisions_setGroundState(arg0, 2);
        }
    }
    switch (arg0->unk94)
    {
    case 2:
        collisions_checkGroundAndWater(arg0);
        break;
    case 3:
        collisions_updateGround(arg0);
        break;
    case 4:
        collisions_updateGroundWhileFalling(arg0);
        break;
    }
    ml_vec3f_copy(arg0->unk58, arg0->unk4C);
}

s32 func_800C6704(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk8E;
}

s32 collisions_isInWater(UNKfunc_800C68A0_ARG0* arg0)
{
    if (D_801258AC == arg0->unk74)
    {
        return 0;
    }
    return arg0->unk8F;
}


f32 collisions_getGroundProbeHeight(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk78;
}

s32 collisions_getFloorProperties(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk7C;
}

s32 func_800C674C(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk8C;
}

s32 func_800C6754(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk95;
}

void collisions_getGroundNormal(UNKfunc_800C68A0_ARG0* arg0, f32* arg1) {
    ml_vec3f_copy(arg1, arg0->unk64);
}

f32 collisions_getGroundHeight(UNKfunc_800C68A0_ARG0* arg0)
{
    f32 temp_f2;

    if (arg0->unk95 != 0)
    {
        temp_f2 = arg0->unk74 - 15.0f;
        if (arg0->unk70 < temp_f2)
        {
            return temp_f2;
        }
    }
    return arg0->unk70;
}

s32 func_800C67C8(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk0;
}

s32 func_800C67D0(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk9C;
}

f32 collisions_getWaterHeight(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk74;
}

s32 player_getGroundFlags(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk80;
}

void* player_getTriangleData(UNKfunc_800C68A0_ARG0* arg0) {
    return &arg0->unk10;
}

s32 collisions_getGroundTriangle(UNKfunc_800C68A0_ARG0* arg0) {
    return &arg0->unk4;
}

void player_getFloorColors(UNKfunc_800C68A0_ARG0* arg0, u8 arg1[2][4])
{
    s32 var_v0;
    for (var_v0 = 0; var_v0 < 3; var_v0++)
    {
        arg1[var_v0][0] = arg0->unk40[var_v0][0];
        arg1[var_v0][1] = arg0->unk40[var_v0][1];
        arg1[var_v0][2] = arg0->unk40[var_v0][2];
        arg1[var_v0][3] = arg0->unk40[var_v0][3];
    }
}

void collisions_getFloorVertices(UNKfunc_800C68A0_ARG0* arg0, f32 arg1[3][3])
{
    s32 index;
    for (index = 0; index < 3; index++)
    {
        ml_vec3f_copy(arg1[index], arg0->unk1C[index]);
    }
}

void collisions_setGroundProbeHeight(UNKfunc_800C68A0_ARG0* arg0, f32 arg1) {
    arg0->unk78 = arg1;
}

void collisions_setPosition(UNKfunc_800C68A0_ARG0* arg0, f32* arg1) {
    ml_vec3f_copy(arg0->unk4C, arg1);
}

void collisions_setGroundFilter(UNKfunc_800C68A0_ARG0* arg0, s32 arg1) {
    arg0->unk84 = arg1;
}
void collisions_setGroundStateFlag(UNKfunc_800C68A0_ARG0* arg0, s32 arg1) {
    arg0->unk95 = arg1;
}

void collisions_resetGroundStateFlag(UNKfunc_800C68A0_ARG0* arg0) {
    arg0->unk93 = 1;
}

void collisions_setWaterState(UNKfunc_800C68A0_ARG0* arg0, s32 arg1, f32 arg2)
{
    if ((arg0->unk9C != 0) && (arg1 == 0))
    {
        arg0->unk93 = 1;
    }
    if (arg1 != 0)
    {
        arg0->unk98 = arg2;
    }
    arg0->unk9C = arg1;
}
