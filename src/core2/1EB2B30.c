#include "core2/1EB2B30.h"


void multiChar_remove(s32 arg0) {
    s32 pad_top;
    s32 temp_v0;

    bs_multiCharErase(arg0);
    temp_v0 = character_getSplitTransformation();
    _glcutDll_setReturnMap(transform_multiCharGetMap(temp_v0));
    character_setStoredSelected(temp_v0, 1);
    _glcutDll_entrypoint_12(1);
}


void multiChar_createExisting(void) {
    s32 var_s0;

    var_s0 = 0;
    if (character_getMaxCharacters() > 0) {
        do {
            if (character_existsAtIndex(var_s0) != 0) {
                bs_multiCharCreate(var_s0);
            }
            var_s0 += 1;
        } while (var_s0 < character_getMaxCharacters());
    }
}

void func_800D92EC(void) {
}


void multiChar_removeStored(void) {
    s32 sp1C;
    s32 temp_v0;

    temp_v0 = character_getStoredSelectedTransform();
    sp1C = temp_v0;
    if (character_hasStoredTransform(temp_v0) != 0) {
        bs_multiCharErase(sp1C);
    }
}


void multiChar_updateCharacters(u32 arg0) {
    s32 var_s0;

    var_s0 = 0;
    if (character_getMaxCharacters() > 0) {
        do {
            if (character_existsAtIndex(var_s0) != 0) {
                character_interruptWithValue(var_s0, arg0);
            }
            var_s0 += 1;
        } while (var_s0 < character_getMaxCharacters());
    }
}
