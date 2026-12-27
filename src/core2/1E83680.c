#include "core2/1E83680.h"

s32 heap_makeRoom(s32 arg0) 
{
    if (has_free_block_after(arg0) == 0) {
        ovl_update(2);
    }
    if (has_free_block_after(arg0) == 0) {
        func_800BFCC4(2);
        func_800D6E54(2);
    }
    if (has_free_block_after(arg0) == 0) {
        anim_freeStaleTransforms();
    }
    if (has_free_block_after(arg0) == 0) {
        func_800FFD10(2);
    }
    if (has_free_block_after(arg0) == 0) {
        vtxList_freeBuffersForHeap();
    }
    if (has_free_block_after(arg0) != 0) {
        return 1;
    }
    func_800D58CC();
    map_requestProgressBackup();
    if (has_free_block_after(arg0) == 0) {
        func_800BFCC4(3);
        func_800D6E54(3);
    }
    if (has_free_block_after(arg0) == 0) {
        func_800FFD10(2);
    }
    if (has_free_block_after(arg0) == 0) {
        pem_freeEmitters();
    }
    if (has_free_block_after(arg0) != 0) {
        return 1;
    }
    return 0;
}
