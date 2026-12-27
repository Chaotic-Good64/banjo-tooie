#include "common.h"
#include "vector.h"
extern Vector *D_80127EF8;

typedef struct {
    s32 unk0;
    s16 unk4;
    u8 unk6;
    u8 unk7;
    u8 unk8[0xA0];
} Struct_idworldmake_entry;

typedef struct {
    union {
        s32 unk0;
        void (*func0)(void *, s32, s32, s32, s32);
    };
    void (*unk4)(void *);
} Struct_idworldmake_handler;

typedef struct {
    u8 pad0[8];
    Vector *unk8;
} Struct_idworldmake_80127EF0;

extern Struct_idworldmake_80127EF0 D_80127EF0;
extern Struct_idworldmake_handler D_80800AB0_idworldmake[];

void idworldmake_addEntry(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Struct_idworldmake_entry *entry;
    if (D_80127EF8 == NULL) D_80127EF8 = vector_new(0xA8, 2);
    entry = vector_push_back(&D_80127EF8);
    entry->unk6 = arg2;
    entry->unk0 = arg0;
    entry->unk4 = arg1;
    entry->unk7 = 1;
    ((void (*)(void *, s32, s32, s32, s32))D_80800AB0_idworldmake[entry->unk6].func0)(&entry->unk8, arg3, arg0, entry->unk4, arg4);
}

// One entry of a model's id table, followed by `count` s16 values.
typedef struct {
    s16 id;
    s16 count;
} GlidIdRange;

s16 *_glidmake_getMeshCount(s32);
void idworldmake_addEntry(s32, s32, s32, s32, s32);

// Sorts every entry of a model's id table by its id range.
void idworldmake_initIds(s32 arg0, s32 arg1) {
    s16 *count;
    GlidIdRange *entry;
    s32 i;
    s32 id;

    count = _glidmake_getMeshCount(arg0);
    entry = (GlidIdRange *)(count + 1);
    for (i = 0; i < *count; i++) {
        id = entry->id;
        if (id >= 0x65 && id < 0xC8) {
            idworldmake_addEntry(arg0, id, 0x1, id - 0x64, arg1);
        } else if (id >= 0xC8 && id < 0x12C) {
            idworldmake_addEntry(arg0, id, 0, id - 0xC8, arg1);
        } else if (id >= 0x12C && id < 0x190) {
            idworldmake_addEntry(arg0, id, 0x3, id - 0x12C, arg1);
        } else if (id >= 0x190 && id < 0x1F4) {
            idworldmake_addEntry(arg0, id, 0x2, id - 0x190, arg1);
        } else if (id >= 0x1F4 && id < 0x258) {
            idworldmake_addEntry(arg0, id, 0x4, id - 0x1F4, arg1);
        } else if (id >= 0x258 && id < 0x2BC) {
            idworldmake_addEntry(arg0, id, 0x2, id - 0x258, arg1);
        } else if (id >= 0x2BC && id < 0x320) {
            idworldmake_addEntry(arg0, id, 0x5, id - 0x2BC, arg1);
        } else if (id >= 0x320 && id < 0x384) {
            idworldmake_addEntry(arg0, id, 0x6, id - 0x320, arg1);
        } else if (id >= 0x384 && id < 0x3E8) {
            idworldmake_addEntry(arg0, id, 0x8, id - 0x384, arg1);
        } else if (id >= 0x3E8 && id < 0x44C) {
            idworldmake_addEntry(arg0, id, 0x7, id - 0x3E8, arg1);
        } else if (id >= 0x44C && id < 0x4B0) {
            idworldmake_addEntry(arg0, id, 0x9, id - 0x44C, arg1);
        } else if (id >= 0x4B0 && id < 0x6A4) {
            idworldmake_addEntry(arg0, id, 0xA, id - 0x4B0, arg1);
        } else if (id >= 0x6A4 && id < 0x708) {
            idworldmake_addEntry(arg0, id, 0xB, id - 0x6A4, arg1);
        } else if (id >= 0x708 && id < 0x76C) {
            idworldmake_addEntry(arg0, id, 0xC, id - 0x708, arg1);
        } else if (id >= 0x76C && id < 0x7D0) {
            idworldmake_addEntry(arg0, id, 0xD, id - 0x76C, arg1);
        } else if (id >= 0x7D0 && id < 0x834) {
            idworldmake_addEntry(arg0, id, 0xE, id - 0x7D0, arg1);
        } else if (id >= 0x834 && id < 0x898) {
            idworldmake_addEntry(arg0, id, 0xA, id - 0x4B0, arg1);
        } else if (id >= 0x898 && id < 0x8FC) {
            idworldmake_addEntry(arg0, id, 0xF, id - 0x898, arg1);
        }
        entry = (GlidIdRange *)((s16 *)entry + entry->count) + 1;
    }
}

// Adds the entry with id `id` of a model's id table as if its id was `newId`.
void idworldmake_replaceId(s32 arg0, s32 newId, s32 id, s32 arg3) {
    s16 *count;
    GlidIdRange *entry;
    s32 i;

    count = _glidmake_getMeshCount(arg0);
    entry = (GlidIdRange *)(count + 1);
    for (i = 0; i < *count; i++) {
        if (id == entry->id) {
            if (newId >= 0x65 && newId < 0xC8) {
                idworldmake_addEntry(arg0, entry->id, 0x1, newId - 0x64, arg3);
            } else if (newId >= 0xC8 && newId < 0x12C) {
                idworldmake_addEntry(arg0, entry->id, 0x0, newId - 0xC8, arg3);
            } else if (newId >= 0x12C && newId < 0x190) {
                idworldmake_addEntry(arg0, entry->id, 0x3, newId - 0x12C, arg3);
            } else if (newId >= 0x190 && newId < 0x1F4) {
                idworldmake_addEntry(arg0, entry->id, 0x2, newId - 0x190, arg3);
            } else if (newId >= 0x1F4 && newId < 0x258) {
                idworldmake_addEntry(arg0, entry->id, 0x4, newId - 0x1F4, arg3);
            } else if (newId >= 0x258 && newId < 0x2BC) {
                idworldmake_addEntry(arg0, entry->id, 0x2, newId - 0x258, arg3);
            } else if (newId >= 0x320 && newId < 0x384) {
                idworldmake_addEntry(arg0, entry->id, 0x6, newId - 0x320, arg3);
            } else if (newId >= 0x384 && newId < 0x3E8) {
                idworldmake_addEntry(arg0, entry->id, 0x8, newId - 0x384, arg3);
            } else if (newId >= 0x3E8 && newId < 0x44C) {
                idworldmake_addEntry(arg0, entry->id, 0x7, newId - 0x3E8, arg3);
            } else if (newId >= 0x44C && newId < 0x4B0) {
                idworldmake_addEntry(arg0, entry->id, 0x9, newId - 0x44C, arg3);
            } else if (newId >= 0x6A4 && newId < 0x708) {
                idworldmake_addEntry(arg0, entry->id, 0xB, newId - 0x6A4, arg3);
            } else if (newId >= 0x708 && newId < 0x76C) {
                idworldmake_addEntry(arg0, entry->id, 0xC, newId - 0x708, arg3);
            } else if (newId >= 0x76C && newId < 0x7CF) {
                idworldmake_addEntry(arg0, entry->id, 0xD, newId - 0x76C, arg3);
            } else if (newId >= 0x2BC && newId < 0x320) {
                idworldmake_addEntry(arg0, entry->id, 0x5, newId - 0x2BC, arg3);
            } else if (newId >= 0x4B0 && newId < 0x6A4) {
                idworldmake_addEntry(arg0, entry->id, 0xA, newId - 0x4B0, arg3);
            } else if (newId >= 0x898 && newId < 0x8FC) {
                idworldmake_addEntry(arg0, entry->id, 0xF, newId - 0x898, arg3);
            }
        }
        entry = (GlidIdRange *)((s16 *)entry + entry->count) + 1;
    }
}

#include "vector.h"

void idworldmake_removeEntries(s32 arg0) {
    Struct_idworldmake_entry *it;
    Struct_idworldmake_entry *end;

    end = vector_end(D_80127EF0.unk8);
    for (it = vector_begin(D_80127EF0.unk8); it < end; it++) {
        if (arg0 == it->unk0) {
            D_80800AB0_idworldmake[it->unk6].unk4(it->unk8);
            vector_erase(D_80127EF0.unk8, vector_index_of(D_80127EF0.unk8, it));
            it = vector_begin(D_80127EF0.unk8);
            end = vector_end(D_80127EF0.unk8);
        }
    }
}

typedef struct { s32 unk0; u8 pad4[2]; u8 unk6; u8 pad7; u8 unk8[0xA0]; } Struct_idworldmake_entry3;
void idworldmake_free(void) {
    u32 temp_v0;
    u32 var_s0;
    void *temp_s1;
    if (D_80127EF8 != NULL) {
        temp_s1 = vector_end(D_80127EF8);
        temp_v0 = (u32)vector_begin(D_80127EF8);
        var_s0 = temp_v0;
        if (temp_v0 < (u32)temp_s1) {
            do {
                D_80800AB0_idworldmake[((Struct_idworldmake_entry3 *)var_s0)->unk6].unk4((void *)(var_s0 + 8));
                var_s0 += 0xA8;
            } while (var_s0 < (u32)temp_s1);
        }
        vector_free(D_80127EF8);
        D_80127EF8 = NULL;
    }
}

void idworldmake_entrypoint_4(void) {
}

extern Vector *D_80127EF8;

void idworldmake_setSectionVisibility(s32 arg0, s32 arg1)
{
  int new_var;
  void *sp18;
  u32 temp_v0;
  u32 var_v1;
  sp18 = vector_end(D_80127EF8);
  temp_v0 = vector_begin(D_80127EF8);
  var_v1 = temp_v0;
  if (temp_v0 < ((u32) sp18))
  {
    new_var = 0xA8;
    do
    {
      if (arg0 == (*((s32 *) (((s8 *) var_v1) + 0))))
      {
        *((s8 *) (((s8 *) var_v1) + 7)) = (s8) arg1;
      }
      var_v1 += new_var;
    }
    while (var_v1 < ((u32) sp18));
  }
}

typedef struct {
    s32 unk0;
    s16 unk4;
    u8 unk6;
    s8 unk7;
    u8 pad8[0xA0];
} Struct_idworldmake_entry6;

void idworldmake_setSectionState(s32 arg0, s32 arg1, s32 arg2) {
    Struct_idworldmake_entry6 *it;
    Struct_idworldmake_entry6 *end;

    end = vector_end(D_80127EF8);
    for (it = vector_begin(D_80127EF8); it < end; it++) {
        if (arg0 == it->unk0 && !((1 << it->unk6) & arg2)) {
            it->unk7 = arg1;
        }
    }
}

void idworldmake_setSectionVariantState(s32 arg0, s32 arg1, s32 arg2)
{
  int new_var;
  void *sp20;
  u32 temp_v0;
  u32 var_v1;
  sp20 = vector_end(D_80127EF8);
  temp_v0 = vector_begin(D_80127EF8);
  var_v1 = temp_v0;
  new_var = temp_v0 < ((u32) sp20);
  if (new_var)
  {
    do
    {
      if ((arg0 == (*((s32 *) (((s8 *) var_v1) + 0)))) && (arg1 == (*((s16 *) (((s8 *) var_v1) + 4)))))
      {
        *((s8 *) (((s8 *) var_v1) + 7)) = (s8) arg2;
      }
      var_v1 += 0xA8;
    }
    while (var_v1 < ((u32) sp20));
  }
}
