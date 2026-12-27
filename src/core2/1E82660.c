#include "core2/1E82660.h"



typedef struct {
	s16 unk0;
	s16 unk2;
	u8 unk4[4];
	s16 unk8[8];
	s32 unk18[8];
	unkStruct800CA334* unk38[8];
	s32 unk58[8];
}UNKD_801276D0;
extern s16 D_80127750;
extern s16 D_80127752;
extern s32 D_80127754;
extern UNKD_801276D0 D_801276D0;

s32 gcbound_init(s32 arg0, s32 arg1) {
    s32 i;

    _gcstatusDll_setPlayerCount();
    if (_gcsectionDll_hasSectionFlag(_gcsectionDll_getSectionIndex(arg0), 0x20)) {
        D_801276D0.unk2 = _gcstatusDll_getPlayerCount();
    } else {
        D_801276D0.unk2 = 1;
    }
    for (i = 0; i < D_801276D0.unk2; i++) {
        map_addViewport(i);
    }
    for (i = 0; i < 8; i++) {
        D_801276D0.unk8[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        D_801276D0.unk4[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        D_801276D0.unk38[i] = NULL;
    }
    for (i = 0; i < 8; i++) {
        D_801276D0.unk18[i] = 0;
    }
    D_801276D0.unk0 = 0;
}

void gcbound_update(void)
{
	s32 i;
	s32 temp_a0;

	for (i = 0; i < 8; i++) {
		temp_a0 = D_801276D0.unk58[i];
		if (temp_a0 != 0) {
			camera_update(temp_a0);
		}
	}
}
void gcbound_draw(GraphicsBuffers* arg0, s32 arg1)
{
	s32 var_s0;
	for (var_s0 = 0; var_s0 < 8; var_s0++)
	{
		if ((D_801276D0.unk58[var_s0] != 0) && (arg1 == D_801276D0.unk18[var_s0]))
		{
			camera_drawSelectedFloorEffect(arg0, D_801276D0.unk58[var_s0]);
		}
	}
}

void gcbound_free(void)
{
	s32 var_s0;
	for (var_s0 = 0; var_s0 < 8; var_s0++)
	{
		gcbound_removeCharacter(var_s0);
	}
	while (D_801276D0.unk2 != 0)
	{
		map_removeViewport(D_801276D0.unk2 - 1);
		D_801276D0.unk2 -= 1;
	}
}

s32 gcbound_addViewport(void)
{
	map_addViewport(D_801276D0.unk2);
	return D_801276D0.unk2++;
}

s32 gcbound_findFreeViewport(void)
{
	s32 index;
	for (index = 0; index < 4; index++)
	{
		if (D_801276D0.unk4[index] == 0)
		{
			return index;
		}
	}
	return -1;
}

s32 gcbound_addCharacter(s32 arg0, s32 arg1, s32 arg2)
{
  if (arg1 == (-1))
  {
    arg1 = gcbound_findFreeViewport();
    if (1)
    {
    }
  }
  if (arg1 == (-1))
  {
    return -1;
  }
  if (D_801276D0.unk38[arg0] != NULL)
  {
    return D_801276D0.unk8[arg0];
  }
  if (arg2 == (-1))
  {
    arg2 = arg1;
  }
  if (arg2 >= D_801276D0.unk2)
  {
    arg2 = D_801276D0.unk2 - 1;
  }
  D_801276D0.unk0++;
  D_801276D0.unk8[arg0] = arg1;
  D_801276D0.unk4[arg1]++;
  D_801276D0.unk38[arg0] = (unkStruct800CA334 *) camera_newView();
  D_801276D0.unk58[arg0] = camera_new(D_801276D0.unk38[arg0], arg0);
  D_801276D0.unk18[arg0] = arg2;
  if (D_801276D0.unk4[arg1] == 1)
  {
    map_setViewportAspectRatio(arg2, D_801276D0.unk38[arg0]);
  }
  return arg1;
}

void gcbound_selectViewport(s32 charIndex)
{
	s16 temp_a0;

	if (charIndex >= 0) {
		temp_a0 = D_801276D0.unk8[charIndex];
		if (temp_a0 != -1) {
			map_setViewportAspectRatio(temp_a0, D_801276D0.unk38[charIndex], charIndex);
		}
	}
}

void gcbound_removeCharacter(s32 charIndex)
{
	if (charIndex >= 0)
	{
		if (D_801276D0.unk8[charIndex] != -1)
		{
			camera_free(D_801276D0.unk58[charIndex]);
			D_801276D0.unk58[charIndex] = 0;

			if (map_getViewportView(D_801276D0.unk8[charIndex]) == D_801276D0.unk38[charIndex])
			{
				map_clearViewportView(D_801276D0.unk8[charIndex]);
			}
			camera_freeView(D_801276D0.unk38[charIndex]);
			D_801276D0.unk38[charIndex] = NULL;
			D_801276D0.unk4[D_801276D0.unk8[charIndex]]--;
			D_801276D0.unk8[charIndex] = -1;
			D_801276D0.unk0--;
		}
	}
}


void gcbound_setCameraEnabled(s32 arg0, s32 arg1)
{
	s32 i;
	s32 temp_a0;

	for (i = 0; i < 8; i++)
	{
		temp_a0 = D_801276D0.unk58[i];
		if (temp_a0 != 0)
		{
			camera_setEnabled(temp_a0, arg0, arg1);
		}
	}
}

void gcbound_placeCameras(s32 arg0)
{
	s32 i;
	s32 temp_a0;

	for (i = 0; i < 8; i++)
	{
		temp_a0 = D_801276D0.unk58[i];
		if (temp_a0 != 0)
		{
			camera_placeAtStartPosition(temp_a0, arg0);
		}
	}
}

void gcbound_updateClipPlanes(void)
{
	s32 i;

	for (i = 0; i < 8; i++)
	{
		if (D_801276D0.unk58[i] != 0 && gcbound_isCameraSelected(i) != 0)
		{
			camera_updateClipPlanes(D_801276D0.unk58[i]);
		}
	}
}
s32 gcbound_getCamera(s32 arg0)
{
    return D_801276D0.unk58[arg0];
}

f32* gcbound_getCameraPosition(s32 arg0)
{
	return D_801276D0.unk38[arg0];
}

s32 gcbound_getViewport(s32 arg0)
{
	return D_801276D0.unk18[arg0];
}

s32 gcbound_isCameraSelected(s32 arg0)
{
	return D_801276D0.unk38[arg0] == map_getViewportView(D_801276D0.unk18[arg0]);
}

s32 gcbound_getCharacterCount(void) {
	return D_801276D0.unk0;
}

s32 gcbound_getViewportCount(void) {
	return D_801276D0.unk2;
}

u32 gcbound_findCharacterForViewport(s32 arg0)
{
  u32 i;
  u32 result;
  s32 new_var;
  result = -1;
  for (i = 0; i < 8; i++)
  {
    if (func_800F6438(i) && (arg0 == D_801276D0.unk18[i]))
    {
      new_var = gcbound_isCameraSelected(i);
      result = i;
      if (new_var)
      {
        return i;
      }
    }
  }

  return result;
}

void func_800A9514(f32 *arg0, f32 *arg1) {
    f32 position[3];
    f32 distance;
    f32 closest;
    s32 i;

    closest = 3.40282347e+38f;
    for (i = 0; i < 8; i++) {
        if (D_801276D0.unk38[i] != NULL) {
            ml_vec3f_copy_reversed(D_801276D0.unk38[i], position);
            distance = ml_vec3f_distance_sq(position, arg1);
            if (distance < closest) {
                closest = distance;
                ml_vec3f_copy(arg0, position);
            }
        }
    }
}

void gcbound_defrag(void) {
    s32 i;
    unkStruct800CA334 *old;

    for (i = 0; i < 8; i++) {
        if (D_801276D0.unk38[i] != NULL) {
            old = D_801276D0.unk38[i];
            D_801276D0.unk38[i] = camera_defragView(old);
            if (D_801276D0.unk38[i] != old) {
                if (map_getViewportView(D_801276D0.unk18[i]) == old) {
                    map_setViewportAspectRatio(D_801276D0.unk18[i], D_801276D0.unk38[i]);
                }
            }
        }
        if (D_801276D0.unk58[i] != 0) {
            D_801276D0.unk58[i] = camera_defrag(D_801276D0.unk58[i], D_801276D0.unk38[i]);
        }
    }
}

s32 gcbound_getFreeViewportCount(void) {
	return 4 - D_801276D0.unk2;
}

s32 gcbound_getFreeViewports(s32* arg0) {
	s32 index;
	s32 count = 0;
	for (index = 0; index < 4; index++)
	{
		if (D_801276D0.unk4[index] == 0)
		{
			arg0[count] = index;
			count++;
		}
	}
	return count;
}

s32 gcbound_findCharacterByViewport(s32 arg0)
{
	s32 var_s0;
	for (var_s0 = 0; var_s0 < 8; var_s0++)
	{
		if (arg0 == D_801276D0.unk8[var_s0])
		{
			return var_s0;
		}
	}
	return -1;
}

s32 gcbound_getCharacterViewport(s32 arg0)
{
	s32 index;
	for (index = 0; index < 8; index++)
	{
		if (arg0 == D_801276D0.unk8[index])
		{
			return D_801276D0.unk18[index];
		}
	}
	return -1;
}

void gcbound_reset(void)
{
	gcbound_setFramebuffer(0, 0, 0);
}

void gcbound_setFramebuffer(s32 arg0, s32 arg1, s32 arg2) 
{
    D_80127754 = arg0;
    if (arg1 != 0) 
    {
        D_80127750 = (s16) arg1;
    } 
    else 
    {
        D_80127750 = 0x130;
    }
    if (arg2 != 0) 
    {
        D_80127752 = (s16) arg2;
    } 
    else 
    {
        D_80127752 = 0xE4;
    }
    gfx_resetScissor();
    map_setScreenSize(D_80127750, D_80127752);
}

s32 gcbound_getFramebuffer(void)
{
	s32 var_v0;


	if (D_80127754 != 0)
	{
		var_v0 = D_80127754;
	}
	else
	{
		var_v0 = func_80014F00();

	}
	return var_v0;
}