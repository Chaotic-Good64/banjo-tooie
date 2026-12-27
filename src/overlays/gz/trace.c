#include "common.h"
#include "overlays.h"

typedef struct {
    s16 textSize;
    s16 rodataSize;
    s16 dataSize;
    s16 bssSize;
    s16 entrypointCount;
    s16 relocCount;
    s16 unkC;
    u8 nameLength;
    u8 flags;
    u8 pad10[0x1C];
    s16 overlayIndex;
    u8 pad2E[0x6];
    void *textStart;
    u32 entrypoints[1];
} Struct_gztrace_overlay;
typedef struct {
    s32 overlayIndex;
    Struct_gztrace_overlay *overlay;
    u32 *entrypoints;
    s32 entrypointCount;
    s32 relocs;
    s32 unk14;
    void **textStart;
    char *name;
    s32 text;
    s32 rodata;
    s32 data;
    s32 bss;
    s32 end;
} Struct_gztrace_info;

extern Struct_gztrace_info B_80800A70_gztrace;
extern char B_80800AA8_gztrace[];
extern Syscall overlay_syscalls[];
extern s32 overlay_syscalls_end;

void crash_printf(const char *, ...);
Struct_gztrace_overlay *func_80081AA4(u32);

s32 gztrace_isCodeAddress(u32 arg0);
void gztrace_copyString(char *dst, char *src);
void gztrace_appendString(char *dst, char *src);
s32 gztrace_getStringLength(char *arg0);
void gztrace_shortenString(char *dst, char *src, s32 arg2, char arg3, s32 arg4);
char *gztrace_writeHex(u32 value, s32 size, char *dst);
void gztrace_setOverlayInfo(Struct_gztrace_overlay *overlay);
s32 gztrace_unwindFrame(u32 *arg0, u32 *arg1, u32 *arg2, u32 *arg3, u32 arg4);
void gztrace_printFrames(u32 arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4);

s32 gztrace_isCodeAddress(u32 arg0) {
    if ((arg0 < 0x80000000U) || (arg0 >= 0x80800001U) || (arg0 & 3)) {
        return 0;
    }
    return 1;
}

void gztrace_copyString(char *dst, char *src) {
    while ((*dst++ = *src++) != 0) {
    }
}

void gztrace_appendString(char *dst, char *src) {
    char *end = dst;

    while (*end++) {
    }
    end--;
    while ((*end++ = *src++) != 0) {
    }
}

s32 gztrace_getStringLength(char *arg0) {
    s32 n = 0;
    char *p = arg0;
    while (*p != 0) {
        n++;
        p++;
    }
    return n;
}

void gztrace_shortenString(char *dst, char *src, s32 arg2, char arg3, s32 arg4) {
    s32 i;
    s32 j;
    s32 length;
    s32 end;

    length = gztrace_getStringLength(src);
    end = arg2 + arg4 + 1;
    if (end >= length) {
        gztrace_copyString(dst, src);
        for (i = length; i < end; i++) {
            dst[i] = ' ';
        }
    } else {
        for (i = 0; i < arg2; i++) {
            dst[i] = src[i];
        }
        dst[i++] = arg3;
        for (j = length - arg4; i < end; i++, j++) {
            dst[i] = *(j + src);
        }
    }
    dst[end] = 0;
}

char *gztrace_writeHex(u32 value, s32 size, char *dst) {
    char *out = dst;
    u8 *bytes = (u8 *)&value;
    s32 i;

    for (i = 4 - size; i < 4; i++) {
        *out = (bytes[i] >> 4) + '0';
        if (*out > '9') {
            *out += 'a' - '9' - 1;
        }
        out++;
        *out = (bytes[i] & 0xF) + '0';
        if (*out > '9') {
            *out += 'a' - '9' - 1;
        }
        out++;
    }
    return out;
}

void gztrace_setOverlayInfo(Struct_gztrace_overlay *overlay) {
    s32 unused = overlay->entrypointCount;

    B_80800A70_gztrace.overlayIndex = overlay->overlayIndex;
    B_80800A70_gztrace.entrypointCount = overlay->entrypointCount;
    B_80800A70_gztrace.overlay = overlay;
    B_80800A70_gztrace.textStart = &overlay->textStart;
    B_80800A70_gztrace.entrypoints = overlay->entrypoints;
    B_80800A70_gztrace.name = (char *)&overlay->entrypoints[overlay->entrypointCount];
    B_80800A70_gztrace.relocs = ((s32)B_80800A70_gztrace.name + overlay->nameLength + 3) & ~3;
    if (unused) {}
    B_80800A70_gztrace.unk14 = overlay->relocCount * 2 + B_80800A70_gztrace.relocs;
    B_80800A70_gztrace.unk14 += 3;
    B_80800A70_gztrace.unk14 &= ~3;
    B_80800A70_gztrace.text = overlay->unkC * 4 + B_80800A70_gztrace.unk14;
    B_80800A70_gztrace.text += 0xF;
    B_80800A70_gztrace.text &= ~0xF;
    B_80800A70_gztrace.rodata = overlay->textSize * 16 + B_80800A70_gztrace.text;
    B_80800A70_gztrace.data = overlay->rodataSize * 16 + B_80800A70_gztrace.rodata;
    B_80800A70_gztrace.bss = overlay->dataSize * 16 + B_80800A70_gztrace.data;
    B_80800A70_gztrace.end = overlay->bssSize * 16 + B_80800A70_gztrace.bss;
}

s32 gztrace_unwindFrame(u32 *arg0, u32 *arg1, u32 *arg2, u32 *arg3, u32 arg4) {
    u32 *sp;
    u32 *pc;
    s32 done;
    u32 instruction;
    u32 start;

    sp = (u32 *)*arg0;
    pc = (u32 *)*arg1;
    start = *arg1;
    done = FALSE;
    *arg3 = *arg1 - 8;
    do {
        instruction = *pc++;
        switch (instruction >> 16) {
            case 0x8FBF: // lw $ra, n($sp)
                arg4 = *(u32 *)((s32)sp + (s16)instruction);
                break;
            case 0x27BD: // addiu $sp, $sp, n
                sp += (s16)instruction >> 2;
                break;
            case 0x3E0: // jr $ra
                done = TRUE;
                break;
        }
    } while (!done);
    instruction = *pc;
    if (instruction >> 16 == 0x27BD) {
        sp += (s16)instruction >> 2;
    }
    *arg1 = arg4;
    *arg0 = (u32)sp;
    if (arg4 != 0) {
        instruction = ((u32 *)arg4)[-2];
        switch (instruction >> 26) {
            case 3: // jal
                *arg2 = ((instruction - 0x0C000000) << 2) + 0x80000000;
                return 1;
            case 0:
                if ((instruction & 0x3F) == 9) { // jalr
                    *arg2 = 0;
                    return 1;
                }
                break;
            default:
                return 0;
        }
    }
    return 0;
}

void gztrace_printFrames(u32 arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    u32 sp5C;
    u32 sp58;
    s32 i;
    s32 target;
    s32 start;
    Struct_gztrace_overlay *overlay;

    i = 0;
    while (i < 16 && gztrace_unwindFrame(&arg1, &arg0, &sp5C, &sp58, arg2)) {
        target = sp5C;
        start = sp58;
        overlay = func_80081AA4(sp5C != 0 ? sp5C : sp58);
        if (overlay != NULL) {
            gztrace_setOverlayInfo(overlay);
            gztrace_shortenString(B_80800AA8_gztrace, B_80800A70_gztrace.name, 13, '~', 2);
            if (arg3 == 0) {
                if (target != 0 && (target < (s32)overlay_syscalls || target > (s32)&overlay_syscalls_end)) {
                    target -= B_80800A70_gztrace.text;
                }
                start -= B_80800A70_gztrace.text;
            }
        } else {
            gztrace_shortenString(B_80800AA8_gztrace, "core", 13, '~', 2);
        }
        switch (arg3) {
            case 0:
                gztrace_appendString(B_80800AA8_gztrace, " (********,********) ");
                gztrace_writeHex(((u32 *)arg1)[0], 4, &B_80800AA8_gztrace[0x12]);
                gztrace_writeHex(((u32 *)arg1)[1], 4, &B_80800AA8_gztrace[0x1B]);
                break;
            case 1:
                gztrace_appendString(B_80800AA8_gztrace, " SP: ********    PC: ");
                gztrace_writeHex(arg1, 4, &B_80800AA8_gztrace[0x15]);
                break;
        }
        if (sp5C != 0) {
            gztrace_writeHex(target, 4, &B_80800AA8_gztrace[0x25]);
        } else {
            gztrace_appendString(&B_80800AA8_gztrace[0x25], " (*f)() ");
        }
        gztrace_appendString(&B_80800AA8_gztrace[0x2D], "-********");
        gztrace_writeHex(start, 4, &B_80800AA8_gztrace[0x2E]);
        B_80800AA8_gztrace[0x36] = 0;
        if (arg4 == 0) {
            crash_printf("%s\n", B_80800AA8_gztrace);
        }
        i++;
    }
}

void gztrace_entrypoint_0(void) {
}

void gztrace_printStack(OSThread *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 var_s1;
    u32 sp48;
    u32 sp44;
    u32 sp40;
    u32 sp3C;

    sp48 = arg0->context.pc;
    sp44 = (u32) arg0->context.sp;
    var_s1 = (u32) arg0->context.ra;
    crash_printf("Stack trace: %s\n\nSP = %08X, PC = %08X, RA = %08X\n\n", (arg2 == 0) ? "Work-Station" : "N64", sp44, sp48, var_s1);
    if (!gztrace_isCodeAddress(sp48)) {
        sp48 = var_s1;
        var_s1 = 0;
        if (!gztrace_isCodeAddress(sp48)) {
            crash_printf("Unable to trace, invalid PC,RA!\n");
            return;
        }
    }
    while (arg1--) {
        gztrace_unwindFrame(&sp44, &sp48, &sp40, &sp3C, var_s1);
        var_s1 = 0;
    }
    gztrace_printFrames(sp48, sp44, var_s1, arg2, arg3);
}
