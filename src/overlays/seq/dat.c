#include "common.h"

extern s16 D_80800030_seqdat[];
s16 seqdat_getAnimationIndex(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        return D_80800030_seqdat[arg0];
    }
    return 0;
}
