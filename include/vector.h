#ifndef __VECTOR_H__
#define __VECTOR_H__

#include <ultra64.h>

typedef struct {
    s32 element_size;
    void* begin;
    void* end;
    void* mem_end;
    u8 data[];
} Vector;

Vector* vector_getByHandle(s16 arg0);
void vector_clear(Vector* vec);
void* vector_begin(Vector* vec);
void* vector_at(Vector* vec, s32 index);
s32 vector_index_of(Vector* vec, void* element);
s32 vector_size(Vector* vec);
void* vector_end(Vector* vec);
void* vector_push_back(Vector** vec_ptr);
void* vector_pushBackByHandle(s16 arg0);
void* vector_insert(Vector** vec_ptr, s32 index);
void* vector_insertByHandle(s16 arg0, s32 index);
void vector_free(Vector* vec);
void vector_freeByHandle(s16 arg0);
Vector* vector_new(u32 element_size, u32 count);
s16 vector_newByHandle(u32 element_size, u32 count);
void vector_erase(Vector* vec, u32 index);
void vector_erase_unordered(Vector *vec, u32 index);
void vector_pop_back_n(Vector* vec, u32 count);
void vector_assign(Vector* vec, s32 index, void* value);
Vector* vector_defrag(Vector* vec);
void vector_update_pointers(Vector* vec);

#endif
