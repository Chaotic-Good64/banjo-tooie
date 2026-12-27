#define MERGE_OWN_func_800D5E54
#include "core2/1EAED30.h"

extern s32 D_8012B7E8;
extern s32 D_8012B450[];
extern u8 D_8012B658[];
extern s16 D_8012B6E0[];
extern u8 D_8012B7E4;
extern u8 D_8012B7E5;
extern u8 D_8012B7E6;

Vector *vector_new(u32, u32);
Vector *vector_defrag(Vector *);
extern Vector *D_8012B7F0[];
extern Vector *D_8012B7F4;
void *vector_begin(Vector *vec);
void *vector_end(Vector *vec);
void *vector_push_back(Vector **vec_ptr);
void vector_clear(Vector *vec);

typedef struct {
    s32 count;
    s32 ptr; // asset pointer
} Struct_800D5440;

void func_800D5440(ptr)
    s32 ptr;
{
    Struct_800D5440 *start_ptr;
    Struct_800D5440 *end_ptr;
    Struct_800D5440 *iPtr;

    end_ptr = vector_end(D_8012B7F0[0]);
    start_ptr = vector_begin(D_8012B7F0[0]);

    for (iPtr = start_ptr; iPtr < end_ptr && ptr != iPtr->ptr; iPtr++);

    if (iPtr < end_ptr) {
        iPtr->count++;
    } else {
        iPtr = vector_push_back(&D_8012B7F0[0]);
        iPtr->count = 1;
        iPtr->ptr = ptr;
    }
}

s32 func_800D54F0(arg0)
    s32 arg0;
{
    Struct_800D5440 *start_ptr;
    Struct_800D5440 *end_ptr;
    Struct_800D5440 *iPtr;
    s32 j;

    for (j = 0; j < 2; j++) {
        end_ptr = vector_end(D_8012B7F0[j]);
        start_ptr = vector_begin(D_8012B7F0[j]);
        for (iPtr = start_ptr; iPtr < end_ptr && arg0 != iPtr->ptr; iPtr++) {
        }
        if (iPtr < end_ptr) {
            return TRUE;
        }
    }
    return FALSE;
}

void asset_initDeferredFree(void) {
    D_8012B7F0[0] = vector_new(8, 0x10);
    D_8012B7F4 = vector_new(8, 0x10);
}

void asset_processDeferredFree(void)
{
  struct Vector *tmp_a0;
  struct Vector *tmp_v0;
  Struct_800D5440 *iPtr;
  int new_var3;
  int new_var2;
  Struct_800D5440 *start_ptr;
  Struct_800D5440 *endPtr;
  int i;
  int new_var;
  tmp_v0 = D_8012B7F0[0];
  tmp_a0 = D_8012B7F0[1];
  D_8012B7F0[1] = tmp_v0;
  D_8012B7F0[0] = tmp_a0;
  endPtr = vector_end(tmp_a0);
  start_ptr = vector_begin(D_8012B7F0[0]);
  for (iPtr = start_ptr; iPtr < endPtr; iPtr++)
  {
    new_var = (!iPtr->ptr) && (!iPtr->ptr);
    new_var2 = new_var;
    new_var3 = !iPtr->ptr;
    if (new_var2 && new_var3)
    {
    }
    for (i = 0; i < iPtr->count; i++)
    {
      asset_release(iPtr->ptr);
    }

  }

  vector_clear(D_8012B7F0[0]);
}

void asset_defragDeferredFree(void) {
    D_8012B7F0[0] = vector_defrag(D_8012B7F0[0]);
    D_8012B7F4 = vector_defrag(D_8012B7F0[1]);
}

s32 asset_release(void* arg0)
{
    s32 var_v1; // sp24

    if (arg0 != NULL)
    {
        var_v1 = 0;
        while (var_v1 < D_8012B7E4 && (s32)arg0 != D_8012B450[var_v1])
        {
            var_v1++;
        }

        if (var_v1 == D_8012B7E4)
        {
            return 2;
        }

        D_8012B7E5 = var_v1;
        if (D_8012B658[var_v1] == 1)
        {
            heap_free(arg0);
            D_8012B658[var_v1] = D_8012B658[--D_8012B7E4];
            D_8012B450[var_v1] = D_8012B450[D_8012B7E4];
            D_8012B6E0[var_v1] = D_8012B6E0[D_8012B7E4];
            return 0;
        }

        D_8012B658[var_v1]--;
        return 1;
    }

    return 3;
}

void *asset_defragPointer(void *arg0, s32 arg1) {
    s32 i;
    void *r;

    for (i = 0; (i < D_8012B7E4) && ((s32)arg0 != D_8012B450[i]); i++) {
    }
    if (i == D_8012B7E4) {
        return arg0;
    }
    r = defrag(arg0);
    if (r != arg0) {
        D_8012B450[i] = (s32)r;
    }
    return r;
}

void func_800D58AC()
{
    asset_defragDeferredFree();
}


void func_800D58CC(void) {
    gfxBuffers_sync();
    asset_processDeferredFree();
    asset_processDeferredFree();
}

// One asset-table entry word from ROM: offset (26 bits), 2 flag bits, 4-bit type.
typedef struct {
    u32 offset : 26;
    u32 flags : 2;
    u32 type : 4;
} AssetTableWord;
extern AssetTableWord D_8012B440;
extern AssetTableWord D_8012B444;
extern s32 D_8011B900;
extern s32 D_8012B448;
int rom_read_word(s32, void *); // the return value is never used, but IDO keeps v0 free for it
void rom_dma_read(void *, s32, s32);
s32 asset_findSlot(s32);
s32 inflate_isActive(s32);
s32 inflate_getData(s32);
s32 asset_inflate(s32, s32, void *);
s32 _gldbDll_loadAsset(s32, s32 *);
s32 asset_getType(s32 arg0) {
    rom_read_word(D_8011B900 + arg0 * sizeof(u32), &D_8012B440);
    return D_8012B440.type;
}

s32 func_800D593C() 
{
    return 0x3666;
}

s32 asset_getTextureListSize()
{
    return D_8012B7E8;
}

s32 asset_getSize(s32 arg0) {
    rom_read_word(D_8011B900 + arg0 * sizeof(u32), &D_8012B440);
    rom_read_word(D_8011B900 + arg0 * sizeof(u32) + 4, &D_8012B444);
    return D_8012B444.offset - D_8012B440.offset;
}

s32 asset_isCompressed(s32 arg0) {
    rom_read_word(D_8011B900 + arg0 * sizeof(u32), &D_8012B440);
    return D_8012B440.flags & 1;
}

s32 func_800D5A04(s32 arg0) {
    s32 i;

    for (i = 0; i < D_8012B7E4 && arg0 != D_8012B6E0[i]; i++) {
    }
    if (i < D_8012B7E4) {
        return 1;
    }
    return 0;
}

s32 asset_getRomAddress(s32 arg0) {
    rom_read_word(D_8011B900 + arg0 * sizeof(u32), &D_8012B440);
    return D_8012B448 + D_8012B440.offset;
}

s32 asset_findSlot(s32 arg0) {
    s32 i;

    for (i = 0; i < D_8012B7E4 && arg0 != D_8012B6E0[i]; i++) {
    }
    D_8012B7E5 = i;
    if (i == 0x82) {
        return -1;
    }
    return i;
}

void asset_forceLoad(void) {
    D_8012B7E6 = 1;
}

s32 asset_loadById(s32 arg0) {
    s32 size;
    s32 slot;
    s32 asset;
    s32 mode;

    mode = D_8012B7E6;
    D_8012B7E6 = 0;
    slot = asset_findSlot(arg0);
    if (slot < 0) {
        return 0;
    }
    if (slot < D_8012B7E4) {
        D_8012B658[slot]++;
        return D_8012B450[slot];
    }
    rom_read_word(D_8011B900 + arg0 * sizeof(u32), &D_8012B440);
    if (D_8012B440.type == 0 && mode == 0) {
        mode = 2;
    }
    if (inflate_isActive(arg0)) {
        asset = inflate_getData(arg0);
    } else if (D_8012B440.type == 0xA) {
        asset = _gldbDll_loadAsset(arg0, &D_8012B7E8);
    } else if (D_8012B440.flags & 1) {
        asset = asset_inflate(arg0, mode, NULL);
    } else {
        rom_read_word(D_8011B900 + arg0 * sizeof(u32) + 4, &D_8012B444);
        rom_read_word(D_8011B900 + arg0 * sizeof(u32), &D_8012B440);
        size = D_8012B444.offset - D_8012B440.offset;
        D_8012B7E8 = size;
        if (size & 1) {
            size++;
        }
        asset = (s32)heap_alloc(size);
        rom_dma_read((void *)asset, D_8012B448 + D_8012B440.offset, size);
    }
    D_8012B7E5 = D_8012B7E4;
    D_8012B658[D_8012B7E4] = 1;
    D_8012B450[D_8012B7E4] = asset;
    D_8012B6E0[D_8012B7E4] = arg0;
    D_8012B7E4++;
    return asset;
}

extern u8 assets_ROM_START[];
void inflate_freeAll(void);
void asset_init(void) {
    D_8012B7E6 = 0;
    asset_initDeferredFree();
    D_8012B7E4 = 0;
    D_8012B448 = (s32)assets_ROM_START + 0xD9A4;
    inflate_freeAll();
}

s32 asset_getRomSize(s32 arg0) {
    rom_read_word(D_8011B900 + arg0 * sizeof(u32), &D_8012B440);
    rom_read_word(D_8011B900 + arg0 * sizeof(u32) + 4, &D_8012B444);
    return D_8012B444.offset - D_8012B440.offset;
}


void func_800D5E28(s32 *arg0) {
    func_800D5440(*arg0);
    *arg0 = 0;
}

void asset_freeDeferred()
{
    func_800D5440();
}

void func_800D5E74(void) 
{
    asset_processDeferredFree();
}

void func_800D5E94()
{
    func_800D54F0();
}

s32 asset_copyToBuffer(s32 arg0, void *arg1, s32 arg2) {
    s32 pad;
    s32 size;
    s32 aligned;

    if (asset_findSlot(arg0) < 0) {
        return 0;
    }
    rom_read_word(D_8011B900 + arg0 * sizeof(u32), &D_8012B440);
    if (D_8012B440.flags & 1) {
        asset_inflate(arg0, 0, arg1);
        aligned = D_8012B7E8;
    } else {
        rom_read_word(D_8011B900 + arg0 * sizeof(u32) + 4, &D_8012B444);
        size = D_8012B444.offset - D_8012B440.offset;
        if (size & 1) {
            size++;
        }
        aligned = size;
        if (size & 0xF) {
            aligned = size - (size & 0xF) + 0x10;
        }
        if (arg2 >= size) {
            rom_dma_read(arg1, D_8012B448 + D_8012B440.offset, size);
        } else {
            return 0;
        }
    }
    return aligned;
}

void asset_setSize(s32 arg0) {
    D_8012B7E8 = arg0;
}

s32 func_800D5FE8(s32 arg0) {
    s32 i;

    for (i = 0; i < D_8012B7E4 && arg0 != D_8012B6E0[i]; i++) {
    }
    if (i >= D_8012B7E4) {
        return 0;
    }
    return D_8012B450[i];
}
