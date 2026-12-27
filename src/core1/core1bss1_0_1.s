.include "macro.inc"

/* These bss variables were migrated to this standalone file to make bss migration for other C files easier, but they all belong to other C files. */

.section .bss

dlabel rom_ioMesg
/* 1E8E470 80076940 */ .space 0x18

dlabel D_80076958
/* 1E8E488 80076958 */ .space 0x04

dlabel rom_dmaQueue
/* 1E8E48C 8007695C */ .space 0x1C

dlabel D_80076978
/* 1E8E4A8 80076978 */ .space 0x40

dlabel D_800769B8
/* 1E8E4E8 800769B8 */ .space 0x14

dlabel rom_pendingAddr
/* 1E8E4FC 800769CC */ .space 0x04

dlabel rom_pendingSize
/* 1E8E500 800769D0 */ .space 0x10

dlabel D_800769E0
/* 1E8E510 800769E0 */ .space 0x08

dlabel D_800769E8
/* 1E8E518 800769E8 */ .space 0x10

dlabel D_800769F8
/* 1E8E528 800769F8 */ .space 0x08

dlabel D_80076A00
/* 1E8E530 80076A00 */ .space 0x08

dlabel D_80076A08
/* 1E8E538 80076A08 */ .space 0x10

dlabel D_80076A18
/* 1E8E548 80076A18 */ .space 0x08

dlabel D_80076A20
/* 1E8E550 80076A20 */ .space 0x1B0

dlabel D_80076BD0
/* 1E8E700 80076BD0 */ .space 0x10

dlabel D_80076BE0
/* 1E8E710 80076BE0 */ .space 0x800

dlabel D_800773E0
/* 1E8EF10 800773E0 */ .space 0x10

dlabel D_800773F0
/* 1E8EF20 800773F0 */ .space 0x200

dlabel D_800775F0
/* 1E8F120 800775F0 */ .space 0x1B0

dlabel D_800777A0
/* 1E8F2D0 800777A0 */ .space 0x10

dlabel D_800777B0
/* 1E8F2E0 800777B0 */ .space 0xC20

dlabel D_800783D0
/* 1E8FF00 800783D0 */ .space 0x18

dlabel D_800783E8
/* 1E8FF18 800783E8 */ .space 0x50

dlabel D_80078438
/* 1E8FF68 80078438 */ .space 0x18

dlabel D_80078450
/* 1E8FF80 80078450 */ .space 0x28

dlabel D_80078478
/* 1E8FFA8 80078478 */ .space 0x04

dlabel D_8007847C
/* 1E8FFAC 8007847C */ .space 0x04

dlabel D_80078480
/* 1E8FFB0 80078480 */ .space 0x04

dlabel D_80078484
/* 1E8FFB4 80078484 */ .space 0x04

dlabel D_80078488
/* 1E8FFB8 80078488 */ .space 0x04

dlabel D_8007848C
/* 1E8FFBC 8007848C */ .space 0x04

dlabel D_80078490
/* 1E8FFC0 80078490 */ .space 0x04

dlabel D_80078494
/* 1E8FFC4 80078494 */ .space 0x04

dlabel D_80078498
/* 1E8FFC8 80078498 */ .space 0x800

dlabel D_80078C98
/* 1E907C8 80078C98 */ .space 0x1B0

dlabel D_80078E48
/* 1E90978 80078E48 */ .space 0x10

dlabel D_80078E58
/* 1E90988 80078E58 */ .space 0x50

dlabel D_80078EA8
/* 1E909D8 80078EA8 */ .space 0x04

dlabel D_80078EAC
/* 1E909DC 80078EAC */ .space 0x04

dlabel D_80078EB0
/* 1E909E0 80078EB0 */ .space 0x50

dlabel D_80078F00
/* 1E90A30 80078F00 */ .space 0x04

dlabel D_80078F04
/* 1E90A34 80078F04 */ .space 0x04

dlabel D_80078F08
/* 1E90A38 80078F08 */ .space 0x04

dlabel D_80078F0C
/* 1E90A3C 80078F0C */ .space 0x04

dlabel D_80078F10
/* 1E90A40 80078F10 */ .space 0x04

dlabel D_80078F14
/* 1E90A44 80078F14 */ .space 0x04

dlabel D_80078F18
/* 1E90A48 80078F18 */ .space 0x20

dlabel D_80078F38
/* 1E90A68 80078F38 */ .space 0x20

dlabel D_80078F58
/* 1E90A88 80078F58 */ .space 0x04

dlabel D_80078F5C
/* 1E90A8C 80078F5C */ .space 0x04
