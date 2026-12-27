#include "common.h"

typedef struct {
    s32 unk0[3];
    s8 unkC[3];
    s8 unkF;
    u8 unk10;
} Struct_glsavegame_80127618;

extern s32 D_80127614[];
extern Struct_glsavegame_80127618 D_80127618;

void heap_free(void *);
s32 _glgamestore_readSlot(s32, void *);
s32 _glgamedata_isVersionValid(void *);
s32 _glgamedata_checkSections(void *);
void _glgamedata_clear(void *);
s32 _glgamedata_findSection(u8 *, s32, s32 *, u32 *);
s32 _glgamestore_writeSlot(s32, s32);
void aligned4_memcpy(void *, void *, s32);

void *glsavegame_allocBuffer(void);
s32 glsavegame_readSlot(s32 arg0, void *arg1);
s32 glsavegame_getSlotIndex(u8 *arg0);
s32 glsavegame_writeSlot(s32 arg0, s32 arg1);
s32 glsavegame_writeHeader(s32 arg0);
void glsavegame_setActiveSlot(s32 arg0);
void glsavegame_resetActiveSlot(void);

void *glsavegame_allocBuffer(void) {
    return heap_alloc(0x1C0);
}

s32 glsavegame_readSlot(s32 arg0, void *arg1) {
    s32 temp_v0;
    s32 var_v1;
    s32 var_s0 = 3;
loop_1:
    temp_v0 = _glgamestore_readSlot(arg0, arg1);
    var_v1 = temp_v0;
    if (temp_v0 != 0) {
        var_s0--;
        if (var_s0 != 0) goto loop_1;
    }
    if (temp_v0 == 0 && _glgamedata_checkSections(arg1) == 2) {
        var_v1 = 3;
    }
    if (var_v1 == 0 && _glgamedata_isVersionValid(arg1) == 0) {
        var_v1 = 3;
    }
    if (var_v1 != 0) {
        _glgamedata_clear(arg1);
    }
    return var_v1;
}

s32 glsavegame_getSlotIndex(u8 *arg0) {
    s32 offset;
    s32 temp;
    if (_glgamedata_findSection(arg0, 2, &offset, &temp) != 0) {
        return arg0[offset] - 1;
    }
    return -1;
}

void glsavegame_init(void) {
    s32 i;
    s32 ret;
    s32 used[4];
    s32 n;
    void *buf;
    s32 pad;

    ((s8 *)&D_80127618)[0x12] = -1;
    D_80127618.unkF = -1;
    used[3] = 0;
    for (i = 0; i < 3; i++) {
        D_80127618.unkC[i] = -1;
        used[i] = 0;
        D_80127618.unk0[i] = (s32)glsavegame_allocBuffer();
        _glgamedata_clear(D_80127618.unk0[i]);
    }
    buf = glsavegame_allocBuffer();
    for (i = 0; i != 4; i++) {
        ret = glsavegame_readSlot(i, buf);
        if (ret == 0) {
            n = glsavegame_getSlotIndex(buf);
            if (D_80127618.unkC[n] == -1) {
                D_80127618.unkC[n] = i;
                used[i] = 1;
                aligned4_memcpy((void *)D_80127618.unk0[n], buf, 0x1C0);
            } else {
                ret = 2;
            }
        }
        if (ret != 0) {
            D_80127618.unkF = i;
        }
    }
    heap_free(buf);
    used[D_80127618.unkF] = 1;
    for (n = 0; n < 3; n++) {
        for (i = 0; i < 4 && D_80127618.unkC[n] == -1; i++) {
            if (used[i] == 0) {
                used[i] = 1;
                D_80127618.unkC[n] = i;
            }
        }
    }
    D_80127618.unk10 = 1;
    ((u8 *)&D_80127618)[0x11] = 1;
}

s32 glsavegame_writeSlot(s32 arg0, s32 arg1)
{
  s32 temp_v0;
  s32 var_s0;
  void *temp_s3;
  var_s0 = 3;
  temp_s3 = glsavegame_allocBuffer();
  loop_1:
  temp_v0 = _glgamestore_writeSlot(arg0, arg1);

  if (temp_v0 == 0)
  {
    glsavegame_readSlot(arg0, temp_s3);
  }
  var_s0 -= 1;
  if ((temp_v0 != 0) && (var_s0 != 0))
  {
    goto loop_1;
  }
  heap_free(temp_s3);
  return temp_v0;
}

s32 glsavegame_writeHeader(s32 arg0) {
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 3;
loop_1:
    temp_v0 = _glgamestore_saveSlot(arg0);
    if (temp_v0 != 0) {
        var_s0 -= 1;
        if (var_s0 != 0) {
            goto loop_1;
        }
    }
    return temp_v0;
}

void glsavegame_free(void) {
    int i;
    for (i = 1; i < 4; i++) {
        if ((void *) D_80127614[i] != NULL) {
            heap_free((void *) D_80127614[i]);
            D_80127614[i] = 0;
        }
    }
    ((u8 *) D_80127614)[0x14] = 0;
}

s32 glsavegame_hasSlot(s32 arg0) {
    return *(u8 *)D_80127614[arg0 + 1] != 0;
}

s32 glsavegame_hasAnySlot(void) {
    int i;
    for (i = 0; i < 3; i++) {
        if (glsavegame_hasSlot(i)) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 glsavegame_getSlot(s32 arg0) {
    return D_80127614[arg0 + 1];
}

s32 glsavegame_entrypoint_5() 
{
    return 0x1;
}

void glsavegame_getSlotCount(s8 *arg0) {
    *arg0 = (*(s8 *)((s8 *)(D_80127614) + 0x16)) + 1;
}

void glsavegame_setActiveSlot(s32 arg0) {
    *(u8 *)((u8 *)D_80127614 + 0x16) = arg0;
}

void glsavegame_resetActiveSlot(void) {
    ((s8 *) D_80127614)[0x16] = -1;
}

s32 glsavegame_save(s32 arg0) {
    s32 ret;
    s32 val;
    s32 prev;
    void *buf;

    buf = glsavegame_allocBuffer();
    val = D_80127618.unkC[arg0];
    prev = D_80127618.unkF;
    glsavegame_setActiveSlot(arg0);
    _glgamedata_write((s32)buf);
    glsavegame_resetActiveSlot();
    ret = glsavegame_writeSlot(prev, buf);
    if (ret == 0) {
        ret = glsavegame_writeHeader(val);
    }
    if (ret == 0) {
        D_80127618.unkC[arg0] = prev;
        D_80127618.unkF = val;
    }
    heap_free(buf);
    return ret;
}

s32 glsavegame_load(s32 arg0) {
    s32 ret;
    s32 pad;
    void *buf;

    buf = glsavegame_allocBuffer();

    ret = glsavegame_readSlot(((s8 *)D_80127614)[arg0 + 0x10], buf);
    if (ret == 0) {
        _glgamedata_read(buf);
    }
    heap_free(buf);
    return ret;
}

s32 glsavegame_restore(s32 arg0) {
    s32 ret;
    s32 val;
    s32 prev;

    val = D_80127618.unkC[arg0];
    prev = D_80127618.unkF;
    ret = glsavegame_writeHeader(val);

    if (ret == 0) {
        D_80127618.unkC[arg0] = prev;
        D_80127618.unkF = val;
        if (D_80127618.unk10) {
            _glgamedata_clear(D_80127618.unk0[arg0]);
        }
    }
    return ret;
}

s32 glsavegame_copySlot(s32 arg0, s32 arg1) {
    s32 ret;
    void *buf;
    s32 val;
    s32 prev;
    s32 pad;

    buf = glsavegame_allocBuffer();
    ret = D_80127618.unkC[arg1];
    val = D_80127618.unkC[arg0];
    prev = D_80127618.unkF;
    ret = glsavegame_readSlot(ret, buf);
    _glgamedata_read(buf);
    glsavegame_setActiveSlot(arg0);
    _glgamedata_write((s32)buf);
    glsavegame_resetActiveSlot();
    if (ret == 0) {
        ret = glsavegame_writeSlot(prev, buf);
    }
    if (ret == 0) {
        ret = glsavegame_writeHeader(val);
    }
    if (ret == 0) {
        D_80127618.unkC[arg0] = prev;
        D_80127618.unkF = val;
        if (D_80127618.unk10) {
            aligned4_memcpy((void *)D_80127618.unk0[arg0], (void *)D_80127618.unk0[arg1], 0x1C0);
        }
    }
    heap_free(buf);
    return ret;
}
