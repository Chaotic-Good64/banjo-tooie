#include "common.h"

typedef struct { s16 unk0; s16 unk2; s16 unk4; } Struct_1E8D2C0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_1E8D2C0_temp_v0;

void aligned4_memcpy(void *, void *, int);
void fla_shrink(Struct_1E8D2C0 **, s32);

void *fla_getBlock(Struct_1E8D2C0 *this, s32 indx) {
    return (void *)((s32)((s16 *)this + 2) + indx * this->unk0);
}

void func_800B39E8(this)
    Struct_1E8D2C0 *this;
{
    Struct_1E8D2C0_temp_v0 *node = (Struct_1E8D2C0_temp_v0 *)&this->unk4;

    node->unk2 = 0;
    if (this->unk2 != 0) {
        node->unk0 = 1;
        node = fla_getBlock(this, node->unk0);
        node->unk0 = 0;
        node->unk2 = this->unk2 - 1;
    } else {
        node->unk0 = 0;
    }
}

void fla_mergeBlocks(Struct_1E8D2C0 *this, Struct_1E8D2C0_temp_v0 *arg1, s32 arg2, s32 arg3) {
    Struct_1E8D2C0_temp_v0 *node;
    Struct_1E8D2C0_temp_v0 *next;

    node = fla_getBlock(this, arg2);
    if (arg1->unk0 == arg2 + arg3) {
        next = fla_getBlock(this, arg1->unk0);
        node->unk0 = next->unk0;
        node->unk2 = next->unk2 + arg3;
    } else {
        node->unk0 = arg1->unk0;
        node->unk2 = arg3;
    }
    if (fla_getBlock(this, arg2 - arg1->unk2) == arg1) {
        arg1->unk2 += node->unk2;
        arg1->unk0 = node->unk0;
    } else {
        arg1->unk0 = arg2;
    }
}

void fla_addFreeBlock(Struct_1E8D2C0 *this, s32 arg1, s32 arg2) {
    s16 *entry;

    entry = (s16 *)&this->unk4;
    while (*entry != 0) {
        s32 index = *entry;

        if (index >= arg1 + arg2) {
            break;
        }
        entry = fla_getBlock(this, index);
    }
    fla_mergeBlocks(this, (Struct_1E8D2C0_temp_v0 *)entry, arg1, arg2);
}


void fla_splitBlock(s32 arg0, Struct_1E8D2C0_temp_v0 *arg1, s16 *arg2, s32 arg3) {
    Struct_1E8D2C0_temp_v0 *temp_v0;

    *arg2 += arg3;
    temp_v0 = fla_getBlock(arg0, *arg2);
    temp_v0->unk0 = (s16) arg1->unk0;
    temp_v0->unk2 = (s16) (arg1->unk2 - arg3);
}

Struct_1E8D2C0_temp_v0 *fla_takeBlock(Struct_1E8D2C0 *arg0, s16 *arg1) {
    Struct_1E8D2C0_temp_v0 *temp_v0;

    temp_v0 = fla_getBlock(arg0, *arg1);
    if (temp_v0->unk2 == 1) {
        *arg1 = temp_v0->unk0;
    } else {
        fla_splitBlock((s32) arg0, temp_v0, arg1, 1);
    }
    return temp_v0;
}

Struct_1E8D2C0_temp_v0 *fla_grow(Struct_1E8D2C0 **arg0, s32 arg1, s32 arg2) {
    Struct_1E8D2C0 *this;
    s32 count;
    s32 newCount;
    Struct_1E8D2C0_temp_v0 *node;
    Struct_1E8D2C0_temp_v0 *prev;

    this = *arg0;
    count = this->unk2;
    newCount = count + arg2;
    this = heap_realloc(this, this->unk0 * newCount + 4);
    this->unk2 = newCount;
    *arg0 = this;
    prev = fla_getBlock(this, arg1);
    prev->unk0 = count;
    node = fla_getBlock(this, prev->unk0);
    node->unk0 = 0;
    node->unk2 = arg2;
    return prev;
}

void *fla_alloc(Struct_1E8D2C0 **arg0, Struct_1E8D2C0_temp_v0 *arg1) {
    Struct_1E8D2C0 *this;
    Struct_1E8D2C0_temp_v0 *node;
    Struct_1E8D2C0_temp_v0 *ret;
    s32 count;
    s32 index;
    void *src;
    s32 old;
    void *dst;

    this = *arg0;
    ret = NULL;
    node = (Struct_1E8D2C0_temp_v0 *)&this->unk4;
    if (this->unk4 == 0) {
        node = fla_grow(arg0, 0, 0xA);
        this = *arg0;
    }
    if (arg1->unk0 == 0) {
        arg1->unk0 = node->unk0;
        ret = fla_takeBlock(this, node);
    } else {
        count = arg1->unk0 + arg1->unk2;
        while (node->unk0 != 0) {
            if (node->unk0 == count) {
                break;
            }
            node = fla_getBlock(this, node->unk0);
        }
        if (node->unk0 != 0) {
            ret = fla_takeBlock(this, node);
        } else {
            count = arg1->unk2 + 1;
            old = arg1->unk0;
            index = 0;
            node = (Struct_1E8D2C0_temp_v0 *)&this->unk4;
            while (node->unk0 != 0) {
                ret = fla_getBlock(this, node->unk0);
                if (ret->unk2 >= count) {
                    break;
                }
                index = node->unk0;
                node = ret;
            }
            if (ret == NULL || ret->unk2 < count) {
                node = fla_grow(arg0, index, count + 5);
                this = *arg0;
            }
            dst = fla_getBlock(this, node->unk0);
            src = fla_getBlock(this, arg1->unk0);
            arg1->unk0 = node->unk0;
            fla_splitBlock(this, dst, node, arg1->unk2);
            aligned4_memcpy(dst, src, arg1->unk2 * this->unk0);
            ret = fla_takeBlock(this, node);
            fla_addFreeBlock(this, old, arg1->unk2);
        }
    }
    arg1->unk2++;
    return ret;
}

void fla_shrink(Struct_1E8D2C0 **arg0, s32 arg1) {
    Struct_1E8D2C0 *this;
    Struct_1E8D2C0_temp_v0 *node;
    Struct_1E8D2C0_temp_v0 *prev;
    s32 indx;
    s32 size;
    s32 newSize;
    s32 next;

    this = *arg0;
    indx = 0;
    prev = NULL;
    node = (Struct_1E8D2C0_temp_v0 *)((s16 *)this + 2);
    while (node->unk0 != 0) {
        prev = node;
        next = node->unk0;
        indx = next;
        node = fla_getBlock(this, next);
    }
    if (node->unk2 + indx == this->unk2 && node->unk2 >= arg1) {
        size = (arg1 > 0) ? arg1 : node->unk2;
        newSize = this->unk2 - size;
        if (arg1 == 0 || arg1 == node->unk2) {
            prev->unk0 = 0;
        } else {
            node->unk2 = node->unk2 - arg1;
        }
        this = heap_realloc(this, this->unk0 * newSize + 4);
        this->unk2 = newSize;
        *arg0 = this;
    }
}

void fla_remove(Struct_1E8D2C0 **arg0, Struct_1E8D2C0_temp_v0 *arg1, s32 arg2) {
    Struct_1E8D2C0 *this;
    s32 found;
    Struct_1E8D2C0_temp_v0 *node;
    s32 indx;
    s32 next;
    s32 count;
    void *dst;

    this = *arg0;
    found = FALSE;
    if (arg2 == 0) {
        node = (Struct_1E8D2C0_temp_v0 *)((s16 *)this + 2);
        indx = 0;
        while (node->unk0 != 0) {
            if (node->unk2 + indx == arg1->unk0) {
                fla_addFreeBlock(this, arg1->unk0, 1);
                arg1->unk0++;
                found = TRUE;
                break;
            }
            next = node->unk0;
            indx = next;
            node = fla_getBlock(this, next);
        }
    }
    if (!found) {
        count = arg1->unk2 - arg2 - 1;
        if (count > 0) {
            dst = fla_getBlock(this, arg1->unk0 + arg2);
            aligned4_memcpy(dst, fla_getBlock(this, arg1->unk0 + arg2 + 1), this->unk0 * count);
        }
        fla_addFreeBlock(this, arg1->unk0 + arg1->unk2 - 1, 1);
    }
    fla_shrink(arg0, 0xA);
    arg1->unk2--;
    if (arg1->unk2 == 0) {
        arg1->unk0 = 0;
    }
}

s32 fla_moveBlock(Struct_1E8D2C0 **arg0, Struct_1E8D2C0_temp_v0 *arg1) {
    Struct_1E8D2C0 *this;
    Struct_1E8D2C0_temp_v0 *prev;
    Struct_1E8D2C0_temp_v0 *node;
    s32 indx;
    s32 sp34;
    s32 next;

    this = *arg0;
    prev = NULL;
    indx = 0;
    node = (Struct_1E8D2C0_temp_v0 *)((s16 *)this + 2);
    while (node->unk0 != 0) {
        if (node->unk2 + indx == arg1->unk0) {
            prev->unk0 = node->unk0;
            sp34 = node->unk2;
            aligned4_memcpy(node, fla_getBlock(this, arg1->unk0), arg1->unk2 * this->unk0);
            arg1->unk0 = indx;
            fla_addFreeBlock(this, arg1->unk0 + arg1->unk2, sp34);
            return 1;
        }
        prev = node;
        next = node->unk0;
        indx = next;
        node = fla_getBlock(this, next);
    }
    return 0;
}

void fla_free(Struct_1E8D2C0 **arg0, Struct_1E8D2C0_temp_v0 *arg1) {
    Struct_1E8D2C0 *this = *arg0;
    s32 index = arg1->unk0;

    if (index != 0) {
        fla_addFreeBlock(this, index, arg1->unk2);
        fla_shrink(arg0, 0xA);
        arg1->unk0 = arg1->unk2 = 0;
    }
}

void fla_reset(Struct_1E8D2C0 *obj) {
    obj->unk0 = obj->unk2 = 0;
}

void *fla_getAllocation(Struct_1E8D2C0 *arg0, s16 *arg1) {
    s32 index = arg1[0];

    return (index != 0) ? fla_getBlock(arg0, index) : NULL;
}

void fla_freePool(void* arg0) 
{
    heap_free(arg0);
}
typedef struct {
    s16 elem_size;
    s16 elem_cnt;
} FLA_1E8D2C0;

FLA_1E8D2C0 *fla_new(s32 size, s32 cnt) {
    FLA_1E8D2C0 *this;
    cnt++;
    this = (FLA_1E8D2C0 *) heap_alloc(size * cnt + sizeof(FLA_1E8D2C0));
    this->elem_size = size;
    this->elem_cnt = cnt;
    func_800B39E8((Struct_1E8D2C0 *)this, cnt);
    return this;
}

void gcbound_shrinkPointPool(s32 arg0)
{
    fla_shrink(arg0,0);
}

s16 fla_getCapacity(Struct_1E8D2C0 *obj) {
    return obj->unk4;
}
