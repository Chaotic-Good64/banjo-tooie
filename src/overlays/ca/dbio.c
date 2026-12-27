#include "common.h"

s32 _cadbfunc_setPosition(f32 *);
s32 _cadbfunc_setRotation(f32 *);
s32 _cadbfunc_setFocusTarget(f32 *);
s32 _cadbfunc_setSpringStrength(f32, f32);
s32 _cadbfunc_entrypoint_9(f32, f32);
s32 _cadbfunc_setSpeed(f32);
s32 _cadbfunc_setFov(f32);
s32 _cadbfunc_setZoom(f32);
s32 _cadbfunc_setNextNode(s16);
s32 _cadbfunc_setMinDistance(f32);
s32 _cadbfunc_setMaxDistance(f32);
s32 _cadbfunc_setFlags(s32);
s32 _cadbfunc_entrypoint_23(s32);
s32 _cadbfunc_entrypoint_25(s32);
s32 _cadbfunc_entrypoint_27(s32);
s32 _cadbfunc_entrypoint_33(f32);
s32 _cadbfunc_setCameraDistance(s32);
s32 _gsmaker_readFloatsTag(s32, s32, f32 *, s32);
s32 _gsmaker_readShortTag(s32, s32, s16 *);
s32 _gsmaker_readFloatTag(s32, s32, f32 *);
s32 _gsmaker_readIntTag(s32, s32, s32 *);
s32 _gsmaker_isExpectedTag(s32, s32);
void cadbmgr_addNode(s32 arg0, s32 arg1);

void cadbio_readNode(s32 arg0);

void cadbio_readNode(s32 arg0) {
    f32 vector[3];
    f32 value;
    s16 half;
    s32 word;
    s32 size;
    s32 offset;

    while (_gsmaker_isExpectedTag(arg0, 0) == 0) {
        if (_gsmaker_readIntTag(arg0, 1, &offset)) {
            continue;
        }
        if (_gsmaker_readIntTag(arg0, 2, &size)) {
            cadbmgr_addNode(offset, size);
            continue;
        }
        if (_gsmaker_readFloatsTag(arg0, 3, vector, 3)) {
            if (!_cadbfunc_setPosition(vector)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readFloatsTag(arg0, 4, vector, 3)) {
            if (!_cadbfunc_setRotation(vector)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readFloatsTag(arg0, 5, vector, 3)) {
            if (!_cadbfunc_setFocusTarget(vector)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readFloatsTag(arg0, 6, vector, 2)) {
            if (!_cadbfunc_setSpringStrength(vector[0], vector[1])) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readFloatsTag(arg0, 7, vector, 2)) {
            if (!_cadbfunc_entrypoint_9(vector[0], vector[1])) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readFloatsTag(arg0, 8, &value, 1)) {
            if (!_cadbfunc_setSpeed(value)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readFloatsTag(arg0, 9, &value, 1)) {
            if (!_cadbfunc_setFov(value)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readFloatsTag(arg0, 17, &value, 1)) {
            if (!_cadbfunc_setZoom(value)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readShortTag(arg0, 10, &half)) {
            if (!_cadbfunc_setNextNode(half)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readFloatTag(arg0, 11, &value)) {
            if (!_cadbfunc_setMinDistance(value)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readFloatTag(arg0, 12, &value)) {
            if (!_cadbfunc_setMaxDistance(value)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readIntTag(arg0, 13, &word)) {
            if (!_cadbfunc_setFlags(word)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readIntTag(arg0, 14, &word)) {
            if (!_cadbfunc_entrypoint_23(word)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readIntTag(arg0, 15, &word)) {
            if (!_cadbfunc_entrypoint_25(word)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readIntTag(arg0, 16, &word)) {
            if (!_cadbfunc_entrypoint_27(word)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readFloatsTag(arg0, 18, &value, 1)) {
            if (!_cadbfunc_entrypoint_33(value)) {
                continue;
            }
            continue;
        }
        if (_gsmaker_readIntTag(arg0, 19, &word)) {
            if (!_cadbfunc_setCameraDistance(word)) {
                continue;
            }
            continue;
        }
    }
}

void cadbio_load(s32 arg0) {
    s32 sp24;

    cadbmgr_free();
    if (_gsmaker_readIntTag(arg0, 0x14, &sp24) == 0) {
        sp24 = 0x7D;
    }
    cadbmgr_initWithCount(sp24);
    if (_gsmaker_isExpectedTag(arg0, 0) == 0) {
        do {
            cadbio_readNode(arg0);
        } while (_gsmaker_isExpectedTag(arg0, 0) == 0);
    }
}
