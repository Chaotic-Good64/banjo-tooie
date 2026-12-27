#include "common.h"

typedef struct { s16 unk0; s32 unk4; } Struct_8012AE70;
#define D_8012AE70_s (*(Struct_8012AE70 *)&D_8012AE70)
extern s16 D_8012AE70;

void collision_setSource(s32 arg0, s32 arg1) {
    D_8012AE70_s.unk0 = arg0;
    D_8012AE70_s.unk4 = arg1;
}

extern s32 D_8012AE74;

s16 collision_getSourceKind(s32 *arg0) {
    if (arg0 != NULL) {
        *arg0 = D_8012AE74;
    }
    return D_8012AE70;
}

void collision_clearSource(void) {
    D_8012AE70_s.unk0 = 0;
    D_8012AE70_s.unk4 = 0;
}
