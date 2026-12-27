#include "common.h"

extern s16 D_80800020_seqdefine[];

s16 seqdefine_getFlagId(s32 arg0) {
    return D_80800020_seqdefine[arg0];
}
