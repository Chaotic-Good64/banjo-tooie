#include "common.h"

extern u8 D_80800030_fxgenlist[];

void *fxgenlist_getPillarCommands(void) {
    return D_80800030_fxgenlist;
}

extern u8 D_8080005C_fxgenlist[];

void *fxgenlist_getJigsawCommands(void) {
    return D_8080005C_fxgenlist;
}

extern u8 D_808000A0_fxgenlist[];

void *fxgenlist_getExplosionCommands(void) {
    return D_808000A0_fxgenlist;
}

extern u8 D_808000D0_fxgenlist[];

void *fxgenlist_entrypoint_3(void) {
    return D_808000D0_fxgenlist;
}
