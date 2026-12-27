#include "core1/1E34F80.h"

#define CRASH_COLUMNS 56
#define CRASH_ROWS 30
#define FONT_WIDTH 5
#define FONT_HEIGHT 7
#define FONT_SHEET_WIDTH 476
#define SCREEN_WIDTH 304
#define FONT_TRANSPARENT 0x11 // font pixels that darken the picture instead of covering it

// The crash screen's text.
typedef struct {
    u8 text[CRASH_ROWS][CRASH_COLUMNS];
    s32 cursorX;
    s32 cursorY;
    s32 unk698;
    s32 unk69C;
    s32 unk6A0;
} Struct_8007D170;

extern Struct_8007D170 D_8007D170;
extern s32 crash_cursorX; // crash screen text cursor x
extern u16 D_8003F778[]; // font: the characters from ' ' on, side by side

void crash_putChar(u8);

// Halves the brightness of a 16-bit pixel.
u16 crash_darkenPixel(u16 pixel) {
    u16 r = ((pixel & 0xF800) / 2) & 0xF800;
    u16 g = ((pixel & 0x7C0) / 2) & 0x7C0;
    u16 b = ((pixel & 0x3E) / 2) & 0x3E;

    return r | g | b | 1;
}

u8 crash_lerpColor(u8 arg0, u8 arg1, f32 arg2) {
    return ((f32)arg1 - (f32)arg0) * arg2 + (f32)arg0;
}

// Blends a colour (r, g, b, a) over a 16-bit pixel.
void crash_blendPixelColor(u16 *pixel, u8 *color) {
    u16 r;
    u16 g;
    u16 b;
    f32 alpha;

    r = (*pixel >> 8) & 0xF8;
    g = (*pixel >> 3) & 0xF8;
    b = (*pixel << 2) & 0xF8;
    if (color[3] != 0) {
        alpha = color[3] / 256.0f;
        r = crash_lerpColor(r, color[0], alpha) & 0xF8;
        g = crash_lerpColor(g, color[1], alpha) & 0xF8;
        b = crash_lerpColor(b, color[2], alpha) & 0xF8;
    }
    *pixel = (r << 8) | (g << 3) | (b >> 2) | 1;
}

// Draws one character of the crash screen's font at a text position.
void crash_drawCharacter(u16 *framebuffer, s32 x, s32 y, u8 character) {
    s32 i;
    s32 fontRow;
    u16 *dst;
    u16 *src;

    x += 2;
    y += 1;
    framebuffer += y * (FONT_HEIGHT * SCREEN_WIDTH) + x * FONT_WIDTH + 2 * SCREEN_WIDTH;
    for (i = 0, fontRow = 0; i != FONT_HEIGHT * SCREEN_WIDTH; i += SCREEN_WIDTH, fontRow += FONT_SHEET_WIDTH) {
        dst = &framebuffer[i];
        src = D_8003F778 + fontRow + (character - ' ') * FONT_WIDTH;
        osInvalDCache(dst, FONT_WIDTH);
        for (x = 0; x < FONT_WIDTH; x++) {
            dst[x] = (src[x] != FONT_TRANSPARENT) ? src[x] : crash_darkenPixel(dst[x]);
        }
        osWritebackDCache(dst, FONT_WIDTH);
    }
}


void crash_putChar(u8 arg0) {
    switch (arg0) {
        case '\t':
            D_8007D170.cursorX = (D_8007D170.cursorX + 7) & ~7;
            if (D_8007D170.cursorX >= 56) {
                crash_putChar('\n');
            }
            break;
        case '\n':
            D_8007D170.cursorX = 0;
            D_8007D170.cursorY++;
            if (D_8007D170.cursorY >= 30) {
                D_8007D170.cursorY -= 30;
                D_8007D170.unk698 = 1;
            }
            if (D_8007D170.unk698) {
                D_8007D170.unk69C--;
                if (D_8007D170.unk69C < 0) {
                    D_8007D170.unk69C += 30;
                }
                bzero(D_8007D170.text[D_8007D170.cursorY], 56);
            }
            break;
        case '\f':
            bzero(&D_8007D170, 0x690);
            /* fallthrough */
        case '\r':
            D_8007D170.cursorX = 0;
            D_8007D170.cursorY = 0;
            D_8007D170.unk69C = 0;
            D_8007D170.unk698 = 0;
            break;
        default:
            if (arg0 >= 0x20 && arg0 < 0x7F) {
                D_8007D170.text[D_8007D170.cursorY][D_8007D170.cursorX] = arg0;
                D_8007D170.cursorX++;
                if (D_8007D170.cursorX >= 56) {
                    crash_putChar('\n');
                }
            }
            break;
    }
}

// Clears the crash screen (prints form feed, character 0x0C).
void crash_clearScreen()
{
    crash_putChar(0xC);
}

// Moves the crash-screen text cursor to column x (0-55).
void crash_setCursorX(u16 x) {
    if (x < 56) {
        crash_cursorX = x;
    }
}

extern s32 crash_cursorY;
// Moves the crash-screen text cursor to row y (0-29).
void crash_setCursorY(u16 num) {
    if (num < 30) {
    crash_cursorY = num;
    }
}

// Moves the crash-screen text cursor.
void crash_setCursor(u16 arg0, u16 arg1) {
    crash_setCursorX(arg0);
    crash_setCursorY(arg1);
}

// Prints `count` characters on the crash screen.
s32 crash_writeChars(u8 *text, s32 count) {
    D_8007D170.unk6A0 = 0;
    while (count--) {
        crash_putChar(*text++);
    }
}

void func_8001DA58(void) {
}

// Draws the crash screen's text into a frame buffer (NULL: the one being drawn).
void crash_drawScreen(u16 *framebuffer) {
    s32 row;
    s32 column;
    s32 screenRow;
    s32 isLeading;
    s32 character;

    if (D_8007D170.unk6A0 == 0) {
        if (framebuffer == NULL) {
            framebuffer = framebuffer_getDrawBuffer();
        }
        osInvalDCache(framebuffer, framebuffer_getSizeBytes());
        for (row = 0; row < CRASH_ROWS; row++) {
            screenRow = (row + D_8007D170.unk69C) % CRASH_ROWS;
            isLeading = TRUE;
            for (column = 0; column < CRASH_COLUMNS; column++) {
                character = D_8007D170.text[row][column];
                if (isLeading) {
                    if (character == '\0' || character == ' ') {
                        continue;
                    }
                    isLeading = FALSE;
                }
                if (character != '\0') {
                    crash_drawCharacter(framebuffer, column, screenRow, character);
                }
            }
        }
        osWritebackDCache(framebuffer, framebuffer_getSizeBytes());
    }
}

// Blends a colour over one character position of the crash screen.
void crash_blendRectColor(u16 *framebuffer, s32 x, s32 y, u8 *color) {
    s32 i;
    s32 j;
    u16 *dst;

    x += 2;
    y += 1;
    framebuffer += y * (FONT_HEIGHT * SCREEN_WIDTH) + x * FONT_WIDTH + 2 * SCREEN_WIDTH;
    for (i = 0; i < FONT_HEIGHT; i++) {
        dst = &framebuffer[i * SCREEN_WIDTH];
        osInvalDCache(dst, FONT_WIDTH);
        for (j = 0; j < FONT_WIDTH; j++) {
            crash_blendPixelColor(&dst[j], color);
            osWritebackDCache(dst, FONT_WIDTH);
        }
    }
}

void crash_toggleDisplay(void) {
    if (D_8007D170.unk6A0 != 0) {
        D_8007D170.unk6A0 = 0;
        return;
    }
    D_8007D170.unk6A0 = 1;
}
