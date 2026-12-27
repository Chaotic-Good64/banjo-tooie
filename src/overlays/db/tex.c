#define MERGE_OWN_heap_free
#include "db/tex.h"
s32 heap_free();

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_dbtex_entry;
typedef struct {
    s32 size;
    s16 count;
    s16 flags;
    Struct_dbtex_entry entries[1];
} Struct_dbtex;
void *heap_alloc_sided(s32, s32);
void asset_inflate(s32, s32, u8 *);
s32 asset_getTextureListSize(void);
void *dbtex_copyTextureList(Struct_dbtex *arg0) {
    Struct_dbtex *copy;
    Struct_dbtex_entry *entry;
    Struct_dbtex_entry *end;
    u8 *data;
    s32 size;

    if (arg0 == NULL) {
        return NULL;
    }
    if (!(arg0->flags & 0x100)) {
        return NULL;
    }
    size = arg0->count * 8 + 8;
    copy = heap_alloc_sided(arg0->size + size, 1);
    rare_memcpy(copy, arg0, size);
    end = (Struct_dbtex_entry *)(copy->count * 8 + 8 + (u8 *)copy);
    data = (u8 *)end;
    for (entry = copy->entries; entry < end; entry++) {
        asset_inflate(entry->unk0 + 0x1EF6, 0, data);
        data += asset_getTextureListSize();
    }
    return copy;
}


void dbtex_freeTextureList(s32 arg0) {
    if (arg0 != 0) {
        heap_free();
    }
}
