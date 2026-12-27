#include "core2/1E8EFC0.h"

typedef struct UNKD_80127F28 {
    f32 unk0;
    UNKD_80127F10* unk4;
    u32 unk8_31 : 1;
    u32 unk8_21 : 10;
    u32 unk8_0 : 21;
}UNKD_80127F28;
extern UNKD_80127F28 D_80127F28[];
extern u8 D_80127F20;

s32 pem_getEmitterByIndex(u8 arg0)
{
    if (D_80127F28[arg0].unk4 == 0)
    {
        D_80127F20 = arg0;
        D_80127F28[arg0].unk4 = func_800B53A4(D_80127F28[arg0].unk8_21);
        particleEmitter_disableAutoFree(D_80127F28[arg0].unk4);
        D_80127F20 = 0;
    }
    D_80127F28[arg0].unk0 = 1.0f;
    return D_80127F28[arg0].unk4;
}

s32 pem_allocEmitterSlot(s32 arg0) {
    s32 i;

    for (i = 1; i < 0x2D; i++) {
        if (!D_80127F28[i].unk8_31) {
            D_80127F28[i].unk8_31++;
            D_80127F28[i].unk4 = NULL;
            D_80127F28[i].unk8_21 = arg0;
            return (u8)i;
        }
    }
    return 0;
}

void pem_freeAll(void)
{
    int index;
    for (index = 1; index < 0x2D; index++)
    {
        if (D_80127F28[index].unk8_31 != 0)
        {
            pem_free(index);
        }
    }
}

void pem_resetEmitterSlots(void)
{
    int index;
    for (index = 1; index < 0x2D; index++)
    {
        D_80127F28[index].unk8_31 = 0;
    }
}

void pem_free(u8 arg0)
{
    if (D_80127F28[arg0].unk4 != 0)
    {
        partEmitMgr_freeEmitter(D_80127F28[arg0].unk4);
    }
    D_80127F28[arg0].unk8_31 = 0;
}

void pem_updateEmitterSlots(void)
{
    int index;
    f32 temp_f20;
    s32 temp_a0;
    temp_f20 = time_getDelta();
    for (index = 1; index < 0x2D; index++)
    {
        if (D_80127F28[index].unk8_31 != 0)
        {
            temp_a0 = D_80127F28[index].unk4;
            if ((temp_a0 != 0) && (particleEmitter_isFinished(temp_a0) != 0))
            {
                D_80127F28[index].unk0 = (f32)(D_80127F28[index].unk0 - temp_f20);
                if (D_80127F28[index].unk0 <= 0.0f) {
                    partEmitMgr_freeEmitter(D_80127F28[index].unk4);
                    D_80127F28[index].unk4 = 0U;
                }
            }
        }
    }
}

void pem_freeEmitters(void)
{
    int index;
    for (index = 1; index < 0x2D; index++)
    {
        if (D_80127F28[index].unk8_31 != 0)
        {
            if ((D_80127F28[index].unk4 != 0) && (index != D_80127F20))
            {
                partEmitMgr_freeEmitter(D_80127F28[index].unk4);
                D_80127F28[index].unk4 = 0U;
            }
        }
    }
}

void pem_defragAll(void)
{
    s32 temp_a0;
    int index;
    for (index = 1; index < 0x2D; index++)
    {
        if (D_80127F28[index].unk8_31 != 0)
        {
            temp_a0 = D_80127F28[index].unk4;
            if (temp_a0 != 0)
            {
                D_80127F28[index].unk4 = partEmitMgr_defragEmitter(temp_a0);
            }
        }
    }
}

void pem_freeWorldEmitters(void)
{
    _fxsparkle_freeEmitter();
    dustEmitter_freeAll();
    graphics_freeWeatherEmitters();
}

void pem_initAll(void)
{
    graphics_initWeatherEmitters();
    _fxsparkle_createEmitter();
    dustEmitter_init();
}