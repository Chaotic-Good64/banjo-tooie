#include "common.h"

typedef struct { u8 pad0[0xC]; s16 unkC; } Struct_800AE6FC;
#include "core1/mlmtx.h"
typedef struct { s32 unk0; s32 unk4; s32 unk8; s16 unkC; s16 unkE; MtxF unk10; } Struct_800ADF98;
void boneList_free(s32, s32, void *);
void boneList_freeHandle(s16);
s32 boneList_defrag(s32, void *);
void heap_freeHandle(s16);
s32 animMtxList_getFromId(s16);
void *heap_getHandlePointer(s16);

typedef struct {
    s32 size;
    s32 capacity;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    MtxF unk10;
    MtxF data[];
} AnimMtxList_1E875C0;
typedef struct {
    s32 unk0;
    s16 count;
} AnimList_1E875C0;

typedef struct { s32 pad0[3]; s16 unkC; } Struct_800AE708_bone;
typedef struct {
    f32 unk0;
    s16 count;
    Struct_800AE708_bone bones[];
} Struct_800AE708_arg3;
void *heap_reallocHandle(s16, s32);
void ml_transformPoint(MtxF *, f32 *, f32 *);
void ml_copyMatrix(MtxF *, s32);
void *boneList_getFromHandle(s16);
void func_800AE820(s32, AnimList_1E875C0 *, MtxF *, s32);

void animMtxList_setBoneless(AnimMtxList_1E875C0 **this_ptr, AnimList_1E875C0 *anim_list) {
    AnimMtxList_1E875C0 *this;
    MtxF *start_ptr, *end_ptr, *i_ptr;

    this = *this_ptr;

    if (this->capacity < anim_list->count) {
        this = (AnimMtxList_1E875C0 *) heap_realloc(this, anim_list->count * sizeof(MtxF) + sizeof(AnimMtxList_1E875C0));
        this->capacity = anim_list->count;
        *this_ptr = this;
    }

    this->size = anim_list->count;
    start_ptr = this->data;
    end_ptr = &start_ptr[this->size];

    func_80019CD4();
    for (i_ptr = start_ptr; i_ptr < end_ptr; i_ptr++) {
        mlMtxGet(i_ptr);
    }
}

void animMtxList_setBonelessById(s16 id, AnimList_1E875C0 *anim_list) {
    AnimMtxList_1E875C0 *this;
    MtxF *start_ptr, *end_ptr, *i_ptr;

    this = (AnimMtxList_1E875C0 *) animMtxList_getFromId(id);
    if (this->capacity < anim_list->count) {
        this = heap_reallocHandle(id, anim_list->count * sizeof(MtxF) + sizeof(AnimMtxList_1E875C0));
        this->capacity = anim_list->count;
    }
    this->size = anim_list->count;
    start_ptr = this->data;
    end_ptr = &start_ptr[this->size];

    func_80019CD4();
    for (i_ptr = start_ptr; i_ptr < end_ptr; i_ptr++) {
        mlMtxGet(i_ptr);
    }
}

typedef struct { u8 pad0[0x10]; u8 unk10[0x40]; u8 unk50[1][0x40]; } Struct_800ADE2C;
void *animMtxList_getBoneMtx(Struct_800ADE2C *base, s32 i) {
    if (i == -1) {
        return base->unk10;
    }
    return base->unk50[i];
}

s32 animMtxList_findBoneMtx(AnimMtxList_1E875C0 *this, Struct_800AE708_arg3 *skeleton, s32 id) {
    MtxF *mtx;
    MtxF *end_ptr;
    Struct_800AE708_bone *bone;

    bone = skeleton->bones;
    if (skeleton->count != this->size) {
        return 0;
    }
    mtx = this->data;
    end_ptr = &mtx[this->size];
    for (; mtx < end_ptr; mtx++, bone++) {
        if (bone->unkC == id) {
            return (s32) mtx;
        }
    }
    return 0;
}

void animMtxList_setBoneMtx(AnimMtxList_1E875C0 *this, Struct_800AE708_arg3 *skeleton, s32 id, MtxF *arg3) {
    MtxF *mtx;
    MtxF *end_ptr;
    Struct_800AE708_bone *bone;

    bone = skeleton->bones;
    if (skeleton->count == this->size) {
        mtx = this->data;
        end_ptr = &mtx[this->size];
        for (; mtx < end_ptr; mtx++, bone++) {
            if (bone->unkC == id) {
                ml_copyMatrix(mtx, (s32) arg3);
            }
        }
    }
}

s32 heap_free(void *);

void animMtxList_free(u8 *arg0)
{
  s32 temp_a1;
  ;
  if ((*((s32 *) (((s8 *) arg0) + 8))) != 0)
  {
    temp_a1 = *((s32 *) (((s8 *) arg0) + 8));
    boneList_free(temp_a1, *((s32 *) (((s8 *) arg0) + 8)), arg0);
  }
  heap_free(arg0);
}

Struct_800ADF98 *animMtxList_new(void) {
    Struct_800ADF98 *this = heap_alloc(sizeof(Struct_800ADF98));

    this->unk0 = 0;
    this->unk4 = 0;
    this->unk8 = 0;
    this->unkC = 0;
    func_80019CD4();
    mlMtxGet(&this->unk10);
    return this;
}

void animMtxList_freeById(s16 id) {
    Struct_800AE6FC *e = (Struct_800AE6FC *)animMtxList_getFromId(id);

    if (e->unkC != 0) {
        boneList_freeHandle(e->unkC);
    }
    heap_freeHandle(id);
}

s16 animMtxList_newId(void) {
    s16 index = heap_allocHandle(0, 0x50);
    u8 *mem = animMtxList_getFromId(index);

    *(s32 *)(mem + 0) = 0;
    *(s32 *)(mem + 4) = 0;
    *(s32 *)(mem + 8) = 0;
    *(s16 *)(mem + 0xC) = 0;
    func_80019CD4();
    mlMtxGet((MtxF *)(mem + 0x10));
    return index;
}

s32 animMtxList_getFromId(s16 id) {
    if (id == 0) {
        return 0;
    }
    return (s32)heap_getHandlePointer(id);
}

s32 func_800AE0B8(s32 *arg0) {
    if (arg0 != NULL) {
        return *arg0;
    }
    return 1;
}

s32 animMtxList_getSize(s32 *arg0) {
    if (arg0 != NULL) {
        return *arg0;
    }
    return 0;
}

s32 func_800AE0E8(s16 id) {
    if (id != 0) {
        return *(s32 *)animMtxList_getFromId(id);
    }
    return 1;
}

s32 animMtxList_getSizeById(s16 id) {
    if (id != 0) {
        return *(s32 *)animMtxList_getFromId(id);
    }
    return 0;
}

void animMtxList_build(AnimMtxList_1E875C0 **this_ptr, AnimList_1E875C0 *anim_list, s32 arg2) {
    AnimMtxList_1E875C0 *this = *this_ptr;

    if (this->capacity < anim_list->count) {
        this = heap_realloc(this, anim_list->count * sizeof(MtxF) + sizeof(AnimMtxList_1E875C0));
        this->capacity = anim_list->count;
        *this_ptr = this;
    }
    this->size = anim_list->count;
    func_800AE820(arg2, anim_list, this->data, this->unk8);
}

void animMtxList_buildById(s16 id, AnimList_1E875C0 *anim_list, s32 arg2) {
    AnimMtxList_1E875C0 *this;

    this = (AnimMtxList_1E875C0 *) animMtxList_getFromId(id);
    if (this->capacity < anim_list->count) {
        this = heap_reallocHandle(id, anim_list->count * sizeof(MtxF) + sizeof(AnimMtxList_1E875C0));
        this->capacity = anim_list->count;
    }
    this->size = anim_list->count;
    func_800AE820(arg2, anim_list, this->data, this->unkC != 0 ? boneList_getFromHandle(this->unkC) : 0);
}

typedef struct {
    s32 unk0;
    s16 count;
    s16 unk6;
} Struct_800AE290_list;

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
} Struct_800AE290_anim;

void boneTransformList_getTransform(s32, s16, f32 *, f32 *, f32 *);
void vec4f_toMatrix3(f32 *, f32 *);
void func_80019BB8(f32 *);
s32 vec4f_isZero(f32 *);

void animMtxList_poseById(s16 arg0, Struct_800AE290_list *arg1, s32 arg2) {
    AnimMtxList_1E875C0 *this;
    MtxF *start_ptr, *end_ptr, *i_ptr;
    Struct_800AE290_anim *anim_ptr;
    s32 pad0[2];
    f32 sp84[4];
    f32 sp74[4];
    f32 sp68[3];
    f32 sp5C[3];
    MtxF *data;
    s32 pad1;

    this = (AnimMtxList_1E875C0 *) animMtxList_getFromId(arg0);
    if (this->capacity < arg1->count) {
        this = heap_reallocHandle(arg0, arg1->count * sizeof(MtxF) + sizeof(AnimMtxList_1E875C0));
        this->capacity = arg1->count;
    }
    this->size = arg1->count;
    start_ptr = this->data;
    end_ptr = &start_ptr[this->size];
    anim_ptr = (Struct_800AE290_anim *) (arg1 + 1);
    for (i_ptr = start_ptr; i_ptr < end_ptr; i_ptr++, anim_ptr++) {
        boneTransformList_getTransform(arg2, anim_ptr->unkC, sp74, sp68, sp5C);
        data = this->data;
        if (anim_ptr->unkE == -1) {
            func_80019CD4();
        } else if (anim_ptr->unkE + 1 != i_ptr - data) {
            mlMtxSet(&data[anim_ptr->unkE]);
        }
        if (!vec4f_isZero(sp74)) {
            vec4f_toMatrix3(sp74, sp84);
            func_80019BB8(sp84);
        }
        mlMtxGet(i_ptr);
    }
}

void mlMtxScale_xyz(f32, f32, f32);

void animMtxList_poseScaledById(s16 arg0, Struct_800AE290_list *arg1, s32 arg2) {
    AnimMtxList_1E875C0 *this;
    MtxF *start_ptr, *end_ptr, *i_ptr;
    Struct_800AE290_anim *anim_ptr;
    s32 pad0[2];
    f32 sp84[4];
    f32 sp74[4];
    f32 sp68[3];
    f32 sp5C[3];
    MtxF *data;
    s32 pad1;

    this = (AnimMtxList_1E875C0 *) animMtxList_getFromId(arg0);
    if (this->capacity < arg1->count) {
        this = heap_reallocHandle(arg0, arg1->count * sizeof(MtxF) + sizeof(AnimMtxList_1E875C0));
        this->capacity = arg1->count;
    }
    this->size = arg1->count;
    start_ptr = this->data;
    end_ptr = &start_ptr[this->size];
    anim_ptr = (Struct_800AE290_anim *) (arg1 + 1);
    for (i_ptr = start_ptr; i_ptr < end_ptr; i_ptr++, anim_ptr++) {
        boneTransformList_getTransform(arg2, anim_ptr->unkC, sp74, sp68, sp5C);
        data = this->data;
        if (anim_ptr->unkE == -1) {
            func_80019CD4();
        } else if (anim_ptr->unkE + 1 != i_ptr - data) {
            mlMtxSet(&data[anim_ptr->unkE]);
        }
        if (!vec4f_isZero(sp74)) {
            vec4f_toMatrix3(sp74, sp84);
            func_80019BB8(sp84);
        }
        mlMtxScale_xyz(sp68[0], sp68[1], sp68[2]);
        mlMtxGet(i_ptr);
    }
}

void mlMtx_toFixedArray(void *, s32, s32, void *);

void animMtxList_toFixed(void *arg0, s32 *arg1) {
    mlMtx_toFixedArray((u8 *)arg0 + 0x10, *arg1, *(s32 *)arg0 + 1, arg0);
    *arg1 = ((*(s32 *)arg0 + 1) << 6) + *arg1;
}

void *animMtxList_defrag(AnimMtxList_1E875C0 *this) {
    if (this->unk8 != 0) {
        this->unk8 = boneList_defrag(this->unk8, this);
    }
    return defrag(this);
}

s32 animMtxList_getBonePosition(AnimMtxList_1E875C0 *this, Struct_800AE708_arg3 *skeleton, s32 id, f32 *arg3) {
    MtxF *mtx;
    MtxF *end_ptr;
    Struct_800AE708_bone *bone;

    bone = skeleton->bones;
    if (skeleton->count != this->size) {
        return 0;
    }
    mtx = this->data;
    end_ptr = &mtx[this->size];
    for (; mtx < end_ptr; mtx++, bone++) {
        if (bone->unkC == id) {
            ml_transformPoint(mtx, arg3, (f32 *) bone);
            return TRUE;
        }
    }
    return 0;
}

void *animMtxList_getBoneOverrides(void *arg0) {
    s16 index = *(s16 *)((u8 *)arg0 + 0xC);

    if (index != 0) {
        return boneList_getFromHandle(index);
    }
    return *(void **)((u8 *)arg0 + 8);
}

void animMtxList_setBoneOverrides(Struct_800AE6FC *obj, s16 arg1) {
    obj->unkC = arg1;
}

typedef struct { f32 unk0; s16 unk4; } Struct_800AE708_arg1;

s32 animMtxList_copyMatchingBones(s32 *arg0, Struct_800AE708_arg1 *arg1, AnimMtxList_1E875C0 **arg2, Struct_800AE708_arg3 *arg3) {
    Struct_800AE708_bone *i_ptr;
    Struct_800AE708_bone *end_ptr;
    MtxF *mtx;
    s32 temp_v0;

    if (!func_800AE0B8(arg0)) {
        return 0;
    }
    if (arg1->unk4 < arg3->count) {
        return 0;
    }
    if (arg1->unk0 != arg3->unk0) {
        return 0;
    }
    animMtxList_setBoneless(arg2, (AnimList_1E875C0 *)arg3);
    end_ptr = arg3->count + arg3->bones;
    for (i_ptr = arg3->bones, mtx = (*arg2)->data; i_ptr < end_ptr; i_ptr++, mtx++) {
        temp_v0 = animMtxList_findBoneMtx(arg0, arg1, i_ptr->unkC);
        if (temp_v0 == 0) {
            return 0;
        }
        ml_copyMatrix(mtx, temp_v0);
    }
    return 1;
}
