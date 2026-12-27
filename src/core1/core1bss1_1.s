.include "macro.inc"

/* These bss variables were migrated to this standalone file to make bss migration for other C files easier, but they all belong to other C files. */

.section .bss

dlabel zbuffer_rawAlloc
/* 1E937F0 8007BCC0 */ .space 0x04

dlabel zbuffer
/* 1E937F4 8007BCC4 */ .space 0x0C

dlabel gfxBuffers_gfx
/* 1E93800 8007BCD0 */ .space 0x04

dlabel D_8007BCD4
/* 1E93804 8007BCD4 */ .space 0x04

dlabel gfxBuffers_mtx
/* 1E93808 8007BCD8 */ .space 0x04

dlabel D_8007BCDC
/* 1E9380C 8007BCDC */ .space 0x04

dlabel gfxBuffers_vtx
/* 1E93810 8007BCE0 */ .space 0x04

dlabel D_8007BCE4
/* 1E93814 8007BCE4 */ .space 0x04

dlabel gfxBuffers_gfxLarge
/* 1E93818 8007BCE8 */ .space 0x04

dlabel D_8007BCEC
/* 1E9381C 8007BCEC */ .space 0x04

dlabel gfxBuffers_mtxLarge
/* 1E93820 8007BCF0 */ .space 0x04

dlabel D_8007BCF4
/* 1E93824 8007BCF4 */ .space 0x04

dlabel gfxTask_ring
/* 1E93828 8007BCF8 */ .space 0x1E0

dlabel gfxTask_nextIndex
/* 1E93A08 8007BED8 */ .space 0x02

dlabel gfxBuffers_frame
/* 1E93A0A 8007BEDA */ .space 0x06

dlabel gfxTask_queueLock
/* 1E93A10 8007BEE0 */ .space 0x18

dlabel D_8007BEF8
/* 1E93A28 8007BEF8 */ .space 0x08

dlabel D_8007BF00
/* 1E93A30 8007BF00 */ .space 0x10

dlabel D_8007BF10
/* 1E93A40 8007BF10 */ .space 0x08

dlabel D_8007BF18
/* 1E93A48 8007BF18 */ .space 0x08

dlabel D_8007BF20
/* 1E93A50 8007BF20 */ .space 0x7C0

dlabel D_8007C6E0
/* 1E94210 8007C6E0 */ .space 0x04

dlabel D_8007C6E4
/* 1E94214 8007C6E4 */ .space 0x0C
