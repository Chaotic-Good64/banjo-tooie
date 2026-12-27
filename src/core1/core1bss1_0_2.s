.include "macro.inc"

/* These bss variables were migrated to this standalone file to make bss migration for other C files easier, but they all belong to other C files. */

.section .bss

dlabel controller_comboFrames
/* 1E914F0 800799C0 */ .space 0x20

dlabel controller_heldFrames
/* 1E91510 800799E0 */ .space 0x18

dlabel D_800799F8
/* 1E91528 800799F8 */ .space 0x0C

dlabel D_80079A04
/* 1E91534 80079A04 */ .space 0x10

dlabel D_80079A14
/* 1E91544 80079A14 */ .space 0xAC

dlabel controller_firstHeldFrames
/* 1E915F0 80079AC0 */ .space 0x34

dlabel D_80079AF4
/* 1E91624 80079AF4 */ .space 0x04

dlabel controller_state
/* 1E91628 80079AF8 */ .space 0x04

dlabel D_80079AFC
/* 1E9162C 80079AFC */ .space 0x3C

dlabel D_80079B38
/* 1E91668 80079B38 */ .space 0x04

dlabel D_80079B3C
/* 1E9166C 80079B3C */ .space 0x04

dlabel controller_pads
/* 1E91670 80079B40 */ .space 0x18

dlabel controller_firstPadCopy
/* 1E91688 80079B58 */ .space 0x08

dlabel D_80079B60
/* 1E91690 80079B60 */ .space 0x18

dlabel D_80079B78
/* 1E916A8 80079B78 */ .space 0x18

dlabel controller_statuses
/* 1E916C0 80079B90 */ .space 0x03

dlabel D_80079B93
/* 1E916C3 80079B93 */ .space 0x0D

dlabel D_80079BA0
/* 1E916D0 80079BA0 */ .space 0x08

dlabel D_80079BA8
/* 1E916D8 80079BA8 */ .space 0x1B0

dlabel D_80079D58
/* 1E91888 80079D58 */ .space 0x10

dlabel D_80079D68
/* 1E91898 80079D68 */ .space 0x01

dlabel D_80079D69
/* 1E91899 80079D69 */ .space 0x03

dlabel controller_connected
/* 1E9189C 80079D6C */ .space 0x04

dlabel D_80079D70
/* 1E918A0 80079D70 */ .space 0x200

dlabel D_80079F70
/* 1E91AA0 80079F70 */ .space 0x08

dlabel D_80079F78
/* 1E91AA8 80079F78 */ .space 0x10

dlabel D_80079F88
/* 1E91AB8 80079F88 */ .space 0x18
