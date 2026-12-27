#include "common.h"

typedef struct {
    u8 type;
    u8 width;
    u8 height;
    u8 data[1];
} Struct_glrtc_header;

void glrtc_decodeAlphaBlock(u8 **, s32, s32);

void glrtc_decodeRgbaBlock(u8 **arg0, u16 *arg1, s32 arg2);
void glrtc_interpolateRgb555(u16 *colors, u16 mask);
void glrtc_decodeRgbBlock(u8 **arg0, s32 arg1, s32 arg2);
void glrtc_writeChannelBlock(u8 *dst, u8 channel, s32 stride, u8 *palette, u32 indices);

void glrtc_decodeTexture(Struct_glrtc_header *arg0, void *arg1) {
    s32 pad;
    u8 *data;
    s32 stride;
    s32 i;
    s32 j;
    Struct_glrtc_header *header;
    s32 pad2[3];

    data = arg0->data;
    header = arg0;
    stride = header->width;
    stride *= 4;
    for (i = 0; i < header->height; i++) {
        for (j = 0; j < header->width; j++) {
            switch (arg0->type) {
                case 0:
                    glrtc_decodeRgbaBlock(&data, ((u16 *)arg1 + i * 4 * stride) + j * 4, stride);
                    break;
                case 1:
                    glrtc_decodeRgbBlock(&data, (s32)(((u32 *)arg1 + i * 4 * stride) + j * 4), stride);
                    break;
                case 2:
                    glrtc_decodeAlphaBlock(&data, (s32)(((u32 *)arg1 + i * 4 * stride) + j * 4), stride);
                    break;
            }
        }
    }
}

void glrtc_decodeRgbaBlock(u8 **arg0, u16 *arg1, s32 arg2) {
    u16 sp44[2];
    u32 sp40;
    u16 sp38[4];
    s32 i;
    s32 j;
    u8 *src;

    src = *arg0;
    bcopy(src, sp44, 4);
    src += 4;
    sp38[0] = sp44[0];
    sp38[1] = 1;
    sp38[2] = 1;
    sp38[3] = sp44[1];
    glrtc_interpolateRgb555(sp38, 0xF800);
    glrtc_interpolateRgb555(sp38, 0x7C0);
    glrtc_interpolateRgb555(sp38, 0x3E);
    bcopy(src, &sp40, 4);
    src += 4;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            arg1[j] = sp38[sp40 & 3];
            sp40 >>= 2;
        }
        arg1 += arg2;
    }
    *arg0 = src;
}

void glrtc_interpolateRgb555(u16 *colors, u16 mask) {
    u16 first;
    u16 last;
    u16 step;

    first = colors[0] & mask;
    last = colors[3] & mask;
    colors[1] |= first + (step = ((last - first) / 3) & mask);
    colors[2] |= last - step;
}

void glrtc_decodeRgbBlock(u8 **arg0, s32 arg1, s32 arg2) {
    u16 sp64[2];
    u8 sp54[4][4];
    s32 i;
    s32 sp4C;
    u8 *src;

    src = *arg0;
    bcopy(src, sp64, 4);
    src += 4;
    sp54[0][0] = (sp64[0] & 0xF800) >> 8;
    sp54[1][0] = (sp64[0] & 0x7C0) >> 3;
    sp54[2][0] = (sp64[0] & 0x3E) << 2;
    sp54[3][0] = 0xFF;
    sp54[0][3] = (sp64[1] & 0xF800) >> 8;
    sp54[1][3] = (sp64[1] & 0x7C0) >> 3;
    sp54[2][3] = (sp64[1] & 0x3E) << 2;
    sp54[3][3] = 0xFF;
    for (i = 0; i < 3; i++) {
        if (sp54[i][0] == sp54[i][3]) {
            sp4C = 0;
        } else {
            bcopy(src, &sp4C, 4);
            src += 4;
        }
        glrtc_writeChannelBlock(arg1, i, arg2, sp54[i], sp4C);
    }
    sp4C = 0;
    glrtc_writeChannelBlock(arg1, i, arg2, sp54[0], sp4C);
    *arg0 = src;
}

void glrtc_decodeAlphaBlock(u8 **arg0, s32 arg1, s32 arg2)
{
  u32 colors[2];
  s32 indices;
  u8 palette[4];
  u8 *src;
  s32 i;
  u8 first;
  u8 last;
  src = *arg0;
  ((u8 *) colors)[3] = src[0];
  ((u8 *) colors)[2] = src[1];
  ((u8 *) colors)[1] = src[2] & 0xF;
  ((u8 *) colors)[7] = src[2];
  ((u8 *) colors)[6] = src[3];
  ((u8 *) colors)[5] = src[4];
  src += 5;
  colors[1] >>= 4;
  for (i = 0; i < 4; i++)
  {
    first = (colors[0] << 3) & 0xFF;
    colors[0] >>= 5;
    last = (colors[1] << 2) << 1;
    colors[1] >>= 5;
    palette[3] = last;
    palette[0] = first;
    if (last == first)
    {
      indices = 0;
    }
    else
    {
      if (indices)
      {
      }
      bcopy(src, &indices, 4);
      src += 4;
    }
    glrtc_writeChannelBlock(arg1, i, arg2, palette, indices);
  }

  *arg0 = src;
}

void glrtc_writeChannelBlock(u8 *dst, u8 channel, s32 stride, u8 *palette, u32 indices) {
    u8 step;
    s32 i;
    s32 j;
    u32 *row;

    if (indices != 0) {
        palette[1] = (step = (palette[3] - palette[0]) / 3) + palette[0];
        palette[2] = palette[3] - step;
    }
    for (i = 0; i < 4; i++) {
        row = (u32 *)dst;
        for (j = 0; j < 4; j++) {
            ((u8 *)&row[j])[channel] = palette[indices & 3];
            indices >>= 2;
        }
        dst += stride * 4;
    }
}
