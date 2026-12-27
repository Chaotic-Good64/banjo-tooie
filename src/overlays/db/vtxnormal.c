#include "common.h"

s32 dbvtxnormal_get(s32 arg0, s32 arg1) {
    return (arg1 * 4) + arg0;
}

void dbvtxnormal_free(void* arg0) 
{
    heap_free(arg0);
}
void *dbvtxnormal_copyNormals(s32 model) {
    void *data;
    s32 size = vtxList_getVertexCount(modelbin_getVtxList(model)) * 4;
    data = heap_alloc(size);

    aligned4_memcpy(data, modelbin_getVtxNormalList(model), size);
    return data;
}
