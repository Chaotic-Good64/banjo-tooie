#include "core2/1EBE020.h"

extern void* D_8012D570;
extern u8 D_801275E0;

typedef struct huft_s {
    u8 e;
    u8 b;
    union {
        u16 n;
        struct huft_s *t;
    } v;
} Huft_1EBE020;

typedef struct {
    u8 *inbuf;
    s32 inptr;
    u8 *window;
    u32 bb;
    u32 bk;
    u32 wp;
    Huft_1EBE020 *tl;
    Huft_1EBE020 *td;
    s32 bl;
    s32 bd;
    Huft_1EBE020 *unk28;
    u32 unk2C;
    u32 unk30;
    u8 *unk34;
    u8 unk38;
    u8 unk39;
    s16 unk3A;
    s16 unk3C;
} Inflate_1EBE020;

extern Inflate_1EBE020 *D_8012D560[];
extern Inflate_1EBE020 *D_8012D564;
extern Inflate_1EBE020 *D_8012D568;
extern Inflate_1EBE020 *D_8012D56C;
extern u16 D_801232C0[];
void rom_readBlock(void *, u32);
s32 asset_getRomAddress(s32);
s32 inflate_readBlockType(Inflate_1EBE020 *);
s32 inflate_decodeBlock(Inflate_1EBE020 *);
s32 inflate_buildDynamicTables(Inflate_1EBE020 *);
s32 inflate_buildFixedTables(Inflate_1EBE020 *);
s32 inflate_copyStoredBlock(Inflate_1EBE020 *);

#define NEEDBITS(n)                                          \
    while (k < (n)) {                                        \
        if (state->inptr >= 0x1800) {                        \
            state->inptr = 0;                                \
            rom_readBlock(state->inbuf, state->unk30);       \
            state->unk30 += 0x1800;                          \
        }                                                    \
        b |= state->inbuf[state->inptr++] << k;              \
        k += 8;                                              \
    }

#define DUMPBITS(n) \
    b >>= (n);      \
    k -= (n);

extern u16 D_80123204[];
extern u8 D_80123244[];
extern u16 D_80123264[];
extern u8 D_801232A0[];

int inflate_buildHuffmanTable(u32 *, u32, u32, u16 *, u8 *, Huft_1EBE020 **, s32 *, Inflate_1EBE020 *);

// Slot in which the file is being decompressed, -1 if there is none.
s32 inflate_findState(s32 id) {
    if (D_8012D560[0] != NULL && id == D_8012D560[0]->unk3A) {
        return 0;
    }
    if (D_8012D564 != NULL && id == D_8012D564->unk3A) {
        return 1;
    }
    if (D_8012D568 != NULL && id == D_8012D568->unk3A) {
        return 2;
    }
    if (D_8012D56C != NULL && id == D_8012D56C->unk3A) {
        return 3;
    }
    return -1;
}


s32 inflate_findFreeState(void) {
    if (*D_8012D560 == 0) {
        return 0;
    }
    if ((*D_8012D560)->unk3A == -1) {
        return 0;
    }
    if (D_8012D564 == NULL) {
        return 1;
    }
    if (D_8012D564->unk3A == -1) {
        return 1;
    }
    if (D_8012D568 == NULL) {
        return 2;
    }
    if (D_8012D568->unk3A == -1) {
        return 2;
    }
    if (D_8012D56C == NULL) {
        return 3;
    }
    if (D_8012D56C->unk3A == -1) {
        return 3;
    }
    return -1;
}

s32 inflate_findFreeState(void);
void inflate_freeState(s32);
void *heap_alloc(s32);

/* runs one step of the decompression of a file, returns TRUE when there is nothing left to do */
s32 inflate_update(s32 arg0) {
    s32 index;
    Inflate_1EBE020 *state;
    u32 size;
    s32 pad;
    s32 result;

    index = inflate_findState(arg0);
    if (index == -1) {
        index = inflate_findFreeState();
        if (index < 0) {
            return 0;
        }
        D_8012D560[index] = heap_alloc(0x40);
        D_8012D560[index]->unk38 = 1;
        D_8012D560[index]->unk3A = arg0;
        D_8012D560[index]->unk3C = 2500;
    }
    state = D_8012D560[index];
    if (state->unk38 == 0) {
        return 1;
    }
    switch (state->unk38) {
    case 1:
        state->unk34 = NULL;
        state->bb = 0;
        state->bk = 0;
        state->wp = 0;
        state->unk28 = heap_alloc(0x2800);
        state->unk30 = asset_getRomAddress(state->unk3A);
        state->inbuf = heap_alloc(0x1800);
        rom_readBlock(state->inbuf, state->unk30);
        state->unk30 += 0x1800;
        size = (*(u32 *) state->inbuf >> 16) * 16;
        state->inptr = 2;
        state->unk34 = heap_alloc(size);
        if (state->unk34 == NULL) {
            inflate_freeState(index);
            return 0;
        }
        state->window = state->unk34;
        state->unk38 = 2;
        return 0;
    case 2:
        state->unk2C = 0;
        result = 0;
        switch (inflate_readBlockType(state)) {
        case 2:
            inflate_buildDynamicTables(state);
            state->unk38 = 3;
            break;
        case 0:
            result = inflate_copyStoredBlock(state);
            state->unk38 = 4;
            break;
        case 1:
            result = inflate_buildFixedTables(state);
            state->unk38 = 4;
            break;
        }
        if (result) {
        }
        return 0;
    case 3:
        if (inflate_decodeBlock(state) == 0) {
            state->unk38 = 4;
        }
        return 0;
    case 4:
        if (state->unk39 != 0) {
            if (state->unk28 != NULL) {
                heap_free(state->unk28);
                state->unk28 = NULL;
            }
            if (state->inbuf != NULL) {
                heap_free(state->inbuf);
                state->inbuf = NULL;
            }
            state->unk38 = 0;
            osWritebackDCache(state->unk34, state->wp);
            return 1;
        }
        state->unk38 = 2;
        return 0;
    case 0:
        return 1;
    }
    return 0;
}

s32 inflate_isActive(s32 id)
{
    if (inflate_findState(id) < 0)
    {
        return 0;
    }
    return 1;
}

void inflate_freeState(s32 index) {
    if (D_8012D560[index] != NULL) {
        if (D_8012D560[index]->unk34 != NULL) {
            heap_free(D_8012D560[index]->unk34);
        }
        if (D_8012D560[index]->inbuf != NULL) {
            heap_free(D_8012D560[index]->inbuf);
        }
        if (D_8012D560[index]->unk28 != NULL) {
            heap_free(D_8012D560[index]->unk28);
        }
        heap_free(D_8012D560[index]);
        D_8012D560[index] = NULL;
    }
}

s32 inflate_free(s32 id)
{
    s32 temp_v0;

    temp_v0 = inflate_findState(id);
    if (temp_v0 < 0)
    {
        return 0;
    }
    inflate_freeState(temp_v0);
    return 1;
}


typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} Struct_1EBE020_temp_a0;

s32 inflate_getData(s32 id) {
    s32 sp24;
    s32 sp20;
    s32 *temp_s0;
    Struct_1EBE020_temp_a0 *temp_a0;
    s32 temp_v0;

    temp_v0 = inflate_findState(id);
    sp24 = temp_v0;
    if (temp_v0 == -1) {
        return 0;
    }
    if (inflate_update(id) == 0) {
        do {

        } while (inflate_update(id) == 0);
    }
    temp_s0 = &D_8012D560[sp24];
    temp_a0 = *temp_s0;
    sp20 = temp_a0->unk34;
    heap_free((void *) temp_a0);
    *temp_s0 = 0;
    return sp20;
}

void inflate_defrag(void)
{
    s32 index;
    s32 var_s0;

    var_s0 = &D_8012D560;
    for (index = 0; index < 4; index++)
    {
        var_s0 = D_8012D560[index];
        if (var_s0 != NULL)
        {
            D_8012D560[index] = defrag(var_s0);
        }
    }
    D_8012D570 = defrag(D_8012D570);
}

void inflate_freeAll(void)
{
    s32 var_s0;
    for (var_s0 = 0; var_s0 < 4; var_s0++)
    {
        inflate_freeState(var_s0);
    }
}

/* gzip inflate_block: read the header of the next block, returns the block type */
s32 inflate_readBlockType(Inflate_1EBE020 *state) {
    u32 t;
    register u32 b;
    register u32 k;

    b = state->bb;
    k = state->bk;
    NEEDBITS(1)
    state->unk39 = b & 1;
    DUMPBITS(1)
    NEEDBITS(2)
    t = b & 3;
    DUMPBITS(2)
    state->bb = b;
    state->bk = k;
    return t;
}

/* gzip inflate_codes: decompress the codes of one block, stopping after unk3C of them */
s32 inflate_decodeBlock(Inflate_1EBE020 *state) {
    register u32 e;
    u32 n;
    u32 d;
    u32 w;
    u32 ml;
    u32 md;
    s32 count;
    Huft_1EBE020 *tl;
    Huft_1EBE020 *td;
    u8 *slide;
    register Huft_1EBE020 *t;
    register u32 b;
    register u32 k;

    count = 0;
    slide = state->window;
    tl = state->tl;
    td = state->td;
    b = state->bb;
    k = state->bk;
    w = state->wp;
    ml = D_801232C0[state->bl];
    md = D_801232C0[state->bd];
    while (TRUE) {
        NEEDBITS((u32) state->bl)
        t = tl + (b & ml);
        e = t->e;
        if (e > 16) {
            do {
                DUMPBITS(t->b)
                e -= 16;
                NEEDBITS(e)
                t = t->v.t + (b & D_801232C0[e]);
                e = t->e;
            } while (e > 16);
        }
        DUMPBITS(t->b)
        if (e == 16) {
            slide[w++] = t->v.n;
        } else {
            if (e == 15) {
                break;
            }
            NEEDBITS(e)
            n = t->v.n + (b & D_801232C0[e]);
            DUMPBITS(e)
            NEEDBITS((u32) state->bd)
            t = td + (b & md);
            e = t->e;
            if (e > 16) {
                do {
                    DUMPBITS(t->b)
                    e -= 16;
                    NEEDBITS(e)
                    t = t->v.t + (b & D_801232C0[e]);
                    e = t->e;
                } while (e > 16);
            }
            DUMPBITS(t->b)
            NEEDBITS(e)
            d = w - t->v.n - (b & D_801232C0[e]);
            DUMPBITS(e)
            do {
                slide[w++] = slide[d++];
            } while (--n);
        }
        if (count++ > state->unk3C) {
            state->wp = w;
            state->bb = b;
            state->bk = k;
            return 1;
        }
    }
    state->wp = w;
    state->bb = b;
    state->bk = k;
    return 0;
}

/* gzip inflate_codes: decompress the codes of one block */
s32 inflate_decodeFinalBlock(Inflate_1EBE020 *state) {
    register u32 e;
    u32 n;
    u32 d;
    u32 w;
    u32 ml;
    u32 md;
    u8 *slide;
    Huft_1EBE020 *tl;
    Huft_1EBE020 *td;
    register Huft_1EBE020 *t;
    register u32 b;
    register u32 k;

    slide = state->window;
    tl = state->tl;
    td = state->td;
    b = state->bb;
    k = state->bk;
    w = state->wp;
    ml = D_801232C0[state->bl];
    md = D_801232C0[state->bd];
    while (TRUE) {
        NEEDBITS((u32) state->bl)
        t = tl + (b & ml);
        e = t->e;
        if (e > 16) {
            do {
                DUMPBITS(t->b)
                e -= 16;
                NEEDBITS(e)
                t = t->v.t + (b & D_801232C0[e]);
                e = t->e;
            } while (e > 16);
        }
        DUMPBITS(t->b)
        if (e == 16) {
            slide[w++] = t->v.n;
        } else {
            if (e == 15) {
                break;
            }
            NEEDBITS(e)
            n = t->v.n + (b & D_801232C0[e]);
            DUMPBITS(e)
            NEEDBITS((u32) state->bd)
            t = td + (b & md);
            e = t->e;
            if (e > 16) {
                do {
                    DUMPBITS(t->b)
                    e -= 16;
                    NEEDBITS(e)
                    t = t->v.t + (b & D_801232C0[e]);
                    e = t->e;
                } while (e > 16);
            }
            DUMPBITS(t->b)
            NEEDBITS(e)
            d = w - t->v.n - (b & D_801232C0[e]);
            DUMPBITS(e)
            do {
                slide[w++] = slide[d++];
            } while (--n);
        }
    }
    state->wp = w;
    state->bb = b;
    state->bk = k;
    return 0;
}

/* gzip huft_build: make the decoding tables for a set of code lengths */
int inflate_buildHuffmanTable(u32 *b, u32 n, u32 s, u16 *d, u8 *e, Huft_1EBE020 **t, s32 *m, Inflate_1EBE020 *state) {
    u32 a;
    u32 c[17];
    u32 f;
    s32 g;
    s32 h;
    register u32 i;
    register u32 j;
    register s32 k;
    s32 l;
    register u32 *p;
    register Huft_1EBE020 *q;
    Huft_1EBE020 r;
    Huft_1EBE020 *u[16];
    u32 v[288];
    register s32 w;
    u32 x[17];
    u32 *xp;
    s32 y;
    u32 z;

    bzero(c, sizeof(c));
    p = b;
    i = n;
    do {
        c[*p]++;
        p++;
    } while (--i);
    if (c[0] == n) {
        *t = NULL;
        *m = 0;
        return 0;
    }

    l = *m;
    for (j = 1; j <= 16; j++) {
        if (c[j]) {
            break;
        }
    }
    k = j;
    if ((u32) l < j) {
        l = j;
    }
    for (i = 16; i; i--) {
        if (c[i]) {
            break;
        }
    }
    g = i;
    if ((u32) l > i) {
        l = i;
    }
    *m = l;

    for (y = 1 << j; j < i; j++, y <<= 1) {
        y -= c[j];
    }
    y -= c[i];
    c[i] += y;

    x[1] = j = 0;
    p = c + 1;
    xp = x + 2;
    while (--i) {
        *xp++ = (j += *p++);
    }

    p = b;
    i = 0;
    do {
        if ((j = *p++) != 0) {
            v[x[j]++] = i;
        }
    } while (++i < n);

    x[0] = i = 0;
    p = v;
    h = -1;
    w = -l;
    u[0] = NULL;
    q = NULL;
    z = 0;
    for (; k <= g; k++) {
        a = c[k];
        while (a--) {
            while (k > w + l) {
                h++;
                w += l;
                z = (z = g - w) > (u32) l ? l : z;
                if ((f = 1 << (j = k - w)) > a + 1) {
                    f -= a + 1;
                    xp = c + k;
                    while (++j < z) {
                        if ((f <<= 1) <= *++xp) {
                            break;
                        }
                        f -= *xp;
                    }
                }
                z = 1 << j;
                q = state->unk28 + state->unk2C;
                state->unk2C += z + 1;
                *t = q + 1;
                *(t = &q->v.t) = NULL;
                u[h] = ++q;
                if (h) {
                    x[h] = i;
                    r.b = l;
                    r.e = 16 + j;
                    r.v.t = q;
                    j = i >> (w - l);
                    u[h - 1][j] = r;
                }
            }
            r.b = k - w;
            if (p >= v + n) {
                r.e = 99;
            } else if (*p < s) {
                r.e = *p < 256 ? 16 : 15;
                r.v.n = *p++;
            } else {
                r.e = e[*p - s];
                r.v.n = d[*p++ - s];
            }
            f = 1 << (k - w);
            for (j = i >> w; j < z; j += f) {
                q[j] = r;
            }
            for (j = 1 << (k - 1); i & j; j >>= 1) {
                i ^= j;
            }
            i ^= j;
            while ((i & ((1 << w) - 1)) != x[h]) {
                h--;
                w -= l;
            }
        }
    }
    return y != 0 && g != 1;
}

extern u8 D_801231F0[];

/* gzip inflate_dynamic: read the Huffman tables of a block and store them for inflate_decodeBlock */
s32 inflate_buildDynamicTables(Inflate_1EBE020 *state) {
    s32 i;
    u32 j;
    u32 l;
    u32 m;
    u32 n;
    Huft_1EBE020 *tl;
    Huft_1EBE020 *td;
    s32 bl;
    s32 bd;
    u32 nb;
    u32 nl;
    u32 nd;
    u32 ll[286 + 30];
    register u32 b;
    register u32 k;

    bl = state->bl;
    bd = state->bd;
    tl = state->tl;
    td = state->td;
    b = state->bb;
    k = state->bk;
    NEEDBITS(5)
    nl = 257 + (b & 0x1F);
    DUMPBITS(5)
    NEEDBITS(5)
    nd = 1 + (b & 0x1F);
    DUMPBITS(5)
    NEEDBITS(4)
    nb = 4 + (b & 0xF);
    DUMPBITS(4)
    for (j = 0; j < nb; j++) {
        NEEDBITS(3)
        ll[D_801231F0[j]] = b & 7;
        DUMPBITS(3)
    }
    for (; j < 19; j++) {
        ll[D_801231F0[j]] = 0;
    }
    bl = 7;
    inflate_buildHuffmanTable(ll, 19, 19, NULL, NULL, &tl, &bl, state);
    n = nl + nd;
    m = D_801232C0[bl];
    i = l = 0;
    while ((u32) i < n) {
        NEEDBITS((u32) bl)
        j = (td = tl + (b & m))->b;
        DUMPBITS(j)
        j = td->v.n;
        if (j < 16) {
            ll[i++] = l = j;
        } else if (j == 16) {
            NEEDBITS(2)
            j = 3 + (b & 3);
            DUMPBITS(2)
            while (j--) {
                ll[i++] = l;
            }
        } else if (j == 17) {
            NEEDBITS(3)
            j = 3 + (b & 7);
            DUMPBITS(3)
            while (j--) {
                ll[i++] = 0;
            }
            l = 0;
        } else {
            NEEDBITS(7)
            j = 11 + (b & 0x7F);
            DUMPBITS(7)
            while (j--) {
                ll[i++] = 0;
            }
            l = 0;
        }
    }
    state->bb = b;
    state->bk = k;
    bl = 9;
    inflate_buildHuffmanTable(ll, nl, 257, D_80123204, D_80123244, &tl, &bl, state);
    bd = 6;
    inflate_buildHuffmanTable(ll + nl, nd, 0, D_80123264, D_801232A0, &td, &bd, state);
    state->bl = bl;
    state->bd = bd;
    state->tl = tl;
    state->td = td;
    return 0;
}

/* gzip inflate_fixed: decode a block that uses the fixed Huffman tables */
s32 inflate_buildFixedTables(Inflate_1EBE020 *arg0) {
    s32 i;
    Huft_1EBE020 *literalTable;
    Huft_1EBE020 *distanceTable;
    s32 literalBits;
    s32 distanceBits;
    u32 lengths[288];

    for (i = 0; i < 144; i++) {
        lengths[i] = 8;
    }
    for (; i < 256; i++) {
        lengths[i] = 9;
    }
    for (; i < 280; i++) {
        lengths[i] = 7;
    }
    for (; i < 288; i++) {
        lengths[i] = 8;
    }
    literalBits = 7;
    inflate_buildHuffmanTable(lengths, 288, 257, D_80123204, D_80123244, &literalTable, &literalBits, arg0);
    for (i = 0; i < 30; i++) {
        lengths[i] = 5;
    }
    distanceBits = 5;
    inflate_buildHuffmanTable(lengths, 30, 0, D_80123264, D_801232A0, &distanceTable, &distanceBits, arg0);
    arg0->bl = literalBits;
    arg0->bd = distanceBits;
    arg0->tl = literalTable;
    arg0->td = distanceTable;
    inflate_decodeFinalBlock(arg0);
    return 0;
}

/* gzip inflate_stored: copy a block that is not compressed */
s32 inflate_copyStoredBlock(Inflate_1EBE020 *state) {
    u32 n;
    u32 w;
    register u32 b;
    register u32 k;
    u8 *slide;

    slide = state->window;
    b = state->bb;
    k = state->bk;
    w = state->wp;
    n = k & 7;
    DUMPBITS(n)
    NEEDBITS(16)
    n = b & 0xFFFF;
    DUMPBITS(16)
    NEEDBITS(16)
    DUMPBITS(16)
    while (n--) {
        NEEDBITS(8)
        slide[w++] = b;
        DUMPBITS(8)
    }
    state->wp = w;
    state->bb = b;
    state->bk = k;
    return 0;
}

void asset_initInflate(void) {
    D_8012D570 = heap_alloc(0x40);
}
void *heap_alloc_sided(s32, s32);
s32 asset_getSize(s32);
void asset_setSize(s32);
void func_80117248(s32, s32, void *);

// Decompresses a whole file at once, into `dst` or else into new memory.
void *asset_inflate(s32 id, s32 side, void *dst) {
    void *output;
    s32 romAddress;
    s32 size;
    u32 header;

    romAddress = asset_getRomAddress(id);
    rom_read_word(romAddress, &header);
    header = (header >> 16) * 16;
    asset_setSize(size = header);
    if (size) {
    }
    if (size) {
    }
    if (dst == NULL) {
        output = heap_alloc_sided(size, side);
        if (output == NULL) {
            return NULL;
        }
    } else {
        output = dst;
    }
    func_80117248(romAddress, asset_getSize(id), output);
    osWritebackDCache(output, size);
    return output;
}

s32 asset_isInflateEnabled(void) {
    return D_801275E0;
}