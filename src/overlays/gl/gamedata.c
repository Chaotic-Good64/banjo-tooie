#include "common.h"

void glgamedata_writeSection(u8 *, s32 *, u8);
void glgamedata_clear(u8 *);
void _glcrc_getChecksum(u8 *, s32);

s32 func_80800000_glgamedata() 
{
    return 0x2;
}

void func_80800008_glgamedata(s8 *arg0) {
    *arg0 = 0x1E;
}

typedef struct {
    s32 (*getSize)(void);
    void (*read)(u8 *, s32);
    void (*write)(u8 *, s32);
} Struct_glgamedata_808004F0;
extern Struct_glgamedata_808004F0 D_808004F0_glgamedata[];
extern u8 D_80800544_glgamedata[];
extern Struct_glgamedata_808004F0 D_808004F4_glgamedata[];

s32 glgamedata_getSize(void) {
    s32 total;
    Struct_glgamedata_808004F0 *entry;
    Struct_glgamedata_808004F0 *end;
    total = 4;
    entry = D_808004F0_glgamedata; end = (Struct_glgamedata_808004F0 *)D_80800544_glgamedata;
    do {
        s32 result = entry->getSize ? entry->getSize() : 0;
        entry++;
        total += result;
        total += 2;
    } while (entry != end);

}

s32 glgamedata_writeHeader(s32 *arg0) {
    *arg0 = 0x4B484A43;
    return 4;
}

void glgamedata_writeSection(u8 *base, s32 *offset, u8 id) {
    s32 size;
    u8 *dst;

    if (D_808004F0_glgamedata[id].getSize) {
        size = D_808004F0_glgamedata[id].getSize();
    } else {
        size = 0;
    }
    dst = *offset + base;
    *dst++ = id;
    *dst++ = size;
    if (D_808004F0_glgamedata[id].write) {
        D_808004F0_glgamedata[id].write(dst, size);
    }
    *offset += size + 2;
}

void glgamedata_write(u8 *base) {
    s32 i;
    s32 offset[1];

    offset[0] = 0;
    glgamedata_clear(base);
    offset[0] = glgamedata_writeHeader((s32 *)base);
    i = 1;
    do {
        glgamedata_writeSection(base, offset, i);
        i++;
    } while (i != 7);
    glgamedata_writeSection(base, offset, 0);
    _glcrc_getChecksum(base, 0x1C0);
}

s32 glgamedata_getHeaderSize(s32 arg0) {
    return 4;
}

s32 glgamedata_readSection(u8 *base, s32 *offset) {
    s32 len;
    u8 *p;
    u8 key;
    s32 pad[2];
    p = *offset + base;

    key = *p++; len = *p++; if (D_808004F0_glgamedata[key].read) D_808004F0_glgamedata[key].read(p, len);
    *offset += len + 2;
    return key;
}


void glgamedata_read(s32 arg0) {
    s32 sp24;

    sp24 = glgamedata_getHeaderSize(arg0);
    if (glgamedata_readSection(arg0, &sp24) != 0) {
        do {

        } while (glgamedata_readSection(arg0, &sp24) != 0);
    }
}

s32 glgamedata_checkHeader(s32 *arg0) {
    return (*arg0 == 0x4B484A43) ? 4 : 0;
}

s32 glgamedata_findSection(u8 *base, u8 key, s32 *off, s32 *len) {
    u8 *p;
    u8 c;

    *off = glgamedata_checkHeader(base);
    if (*off == 0) {
        return 0;
    }
    do {
        p = base + *off;
        c = *p++;
        *len = *p;
        *off += 2;
        if (c == key) {
            return 1;
        }
        *off += *len;
    } while (c != 0);
    return 0;
}

s32 glgamedata_isVersionValid(u8 *arg0)
{
  s32 sp1C;
  s32 sp18;
  if (glgamedata_findSection(arg0, 1U, &sp1C, &sp18) != 0)
  {
    return arg0[sp1C] == 0x1E;
  }
  return 0;
}

s32 glgamedata_checkSections(u8 *base) {
    s32 off;
    u8 *p;
    u8 c;
    s32 size;

    off = glgamedata_checkHeader(base);
    if (off == 0) {
        return 2;
    }
    do {
        p = base + off;
        c = *p++;
        if (c >= 7) {
            return 2;
        }
        size = (D_808004F0_glgamedata[c].getSize != NULL) ? D_808004F0_glgamedata[c].getSize() : 0;
        if (size != *p) {
            return 1;
        }
        off += *p + 2;
    } while (c != 0);
    return 0;
}

void glgamedata_clear(u8 *arg0) {
    s32 i;

    for (i = 0; i < 0x1C0; i++) {
        arg0[i] = 0;
    }
}
