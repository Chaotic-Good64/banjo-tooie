#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_gldialog_80127600;

extern Struct_gldialog_80127600 D_80127600;

void *asset_load(s32);
void asset_setLastLoadedLocked(s32);
void asset_setLastLoadedPinned(s32);

s32 gldialog_getLanguageIndex(void) {
    return 0;
}

s32 gldialog_isAlternateFont(u8 *arg0)
{
  int new_var;
  s32 var_v0;
  var_v0 = (*((u8 *) (((s8 *) arg0) + 0))) == 0xFD;
  new_var = 0;
  if (var_v0 != new_var)
  {
    ;
    return (*((u8 *) (((s8 *) arg0) + 1))) == 0x6A;
  }
}

void gldialog_resetState(void) {
    D_80127600.unk0 = 0;
    D_80127600.unk4 = -1;
}

void gldialog_entrypoint_3(void) {
}

s32 gldialog_loadStringTable(s32 arg0) {
    u8 *data;
    s32 offset;

    D_80127600.unk0 = asset_load(arg0);
    asset_setLastLoadedLocked(1);
    asset_setLastLoadedPinned(1);
    data = (u8 *)D_80127600.unk0 + 1;
    data += gldialog_getLanguageIndex() * 2;
    offset = *data++;
    offset += *data << 8;
    data = (u8 *)D_80127600.unk0 + offset;
    D_80127600.unk4 = arg0;
    return (s32)data;
}

void gldialog_freeStringTable(s32 arg0) {
    asset_setPinned(D_80127600.unk4, 0);
    asset_setLocked(D_80127600.unk4, 0);
    asset_free(D_80127600.unk4);
    D_80127600.unk0 = 0;
    D_80127600.unk4 = -1;
}
