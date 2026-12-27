#include "common.h"

void ml_vec3f_assign_value(f32 *, f32, f32, f32);
s32 _gspropctrl_entrypoint_12(s32);
f32 ml_normalizeAngle_f(f32);

s32 ncstart_findStartPosition(s32 arg0, f32 *arg1, f32 *arg2) {
    Prop *n;
    s32 id = 0x29;

    if (game_isDemoActive()) {
        if ((arg0 > 0) && (arg0 < 9)) {
            id = arg0 + 0xAD;
        }
    } else if ((arg0 > 0) && (arg0 < 0x29)) {
        id = arg0 + 0x29;
    }
    n = (Prop *)_gccubesearch_findByActorIdNearPosition(id, 0);
    if (n != NULL) {
        _nodeprop_getPosition(n, arg1);
        ml_vec3f_assign_value(arg2, 0.0f, ml_normalizeAngle_f(_gspropctrl_entrypoint_12((s32)n) - 180.0f), 0.0f);
        return 1;
    }
    return 0;
}
