#include "common.h"
#include "vector.h"

extern Vector *D_80127EF0[];
extern Vector *D_80127EF4;
extern s32 B_80800160_sufade[3];

Vector* vector_new(u32 element_size, u32 count);
void* vector_push_back(Vector** vec_ptr);
void* vector_begin(Vector* vec);
void* vector_end(Vector* vec);
void graphics_drawViewportColorOverlay(GraphicsBuffers *, s32, s32[3]);
void vector_clear(Vector* vec);

void sufade_addColor(s32 arg0, s32 *color) {
    u8 *entry;

    if (D_80127EF4 == NULL) {
        D_80127EF4 = vector_new(4, 1);
    }
    // the same list as D_80127EF4, reached through its neighbour
    entry = vector_push_back(&D_80127EF0[1]);
    entry[0] = color[0];
    entry[1] = color[1];
    entry[2] = color[2];
    entry[3] = arg0;
}

void sufade_drawColors(s32 arg0) {
    u8 *entry = vector_begin(D_80127EF4);
    u8 *end = vector_end(D_80127EF4);

    for (; entry < end; entry += 4) {
        B_80800160_sufade[0] = entry[0];
        B_80800160_sufade[1] = entry[1];
        B_80800160_sufade[2] = entry[2];
        graphics_drawViewportColorOverlay(arg0, entry[3], B_80800160_sufade);
    }
    vector_clear(D_80127EF4);
}

void sufade_freeColors(void) {
    if (D_80127EF4 != 0) {
        vector_free(D_80127EF4);
        D_80127EF4 = 0;
    }
}
