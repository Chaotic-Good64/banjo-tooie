#include "common.h"

extern s16 D_80800040_gsproplookup[];
s16 gsproplookup_getModelId(u16 *arg0) {
    return D_80800040_gsproplookup[(u32)*arg0 >> 4];
}

extern s16 D_808000F4_gsproplookup[];
s16 gsproplookup_getSpriteId(u16 *arg0) {
    return D_808000F4_gsproplookup[(u32)*arg0 >> 4];
}
