#include "common.h"

extern u8 D_80801478_indrv_audio[];
u8 sfxsource_playSoundList(s32, void *, void *);
void sfxsource_play(u8);

//TOP u8 sfxsource_playSoundList(s32, void *, void *);
//TOP void sfxsource_play(u8);
//TOP extern u8 D_80801478_indrv_audio[];
void refPoints_getPosition(s32, s32, f32 *);
void ml_vec3s_to_vec3f(f32 *, s16 *);
s32 activePlayer_getCameraIndex(void);
void camera_getPositionRotation(s32, f32 *, f32 *);
f32 ml_getYawBetween(f32 *, f32 *);
s32 ml_isAngleWithin(f32, f32, f32);
void sfxsource_scaleVolume(u8, f32);
typedef struct { s32 pad0; s16 position[3]; } AudioPositionData;

void indrv_audio_playAtPosition(ActorMarker *marker, s32 arg1, s32 arg2) {
    f32 position[3];
    u8 handle;
    f32 cameraPosition[3];
    f32 cameraRotation[3];

    if (arg1 >= 0) {
        refPoints_getPosition((s32)marker->unk4, arg1, position);
    } else {
        ml_vec3s_to_vec3f(position, ((AudioPositionData *)marker->unk0)->position);
    }
    handle = sfxsource_playSoundList(0, position, D_80801478_indrv_audio);
    sfxsource_playSoundList(handle & 0xFF, position, (void *)arg2);
    camera_getPositionRotation(activePlayer_getCameraIndex(), cameraPosition, cameraRotation);
    if (!ml_isAngleWithin(cameraRotation[1], ml_getYawBetween(position, cameraPosition), 50.0f)) {
        sfxsource_scaleVolume(handle, 0.25f);
    }
    sfxsource_play(handle);
}


void indrv_audio_playGlobal(ActorMarker *arg0, s32 arg1) {
    u8 temp_v0 = sfxsource_playSoundList(0, NULL, D_80801478_indrv_audio);

    sfxsource_playSoundList(temp_v0 & 0xFF, NULL, (void *)arg1);
    sfxsource_play(temp_v0);
}

#include "gameflags.h"

Actor *actorList_getFromMarker(ActorMarker *);
void indrv_audio_playAtPosition(ActorMarker *, s32, s32);
void indrv_audio_playGlobal(ActorMarker *, s32);

typedef struct {
    u16 id;
    u8 pad2[2];
    s32 sfx;
} Struct_indrv_audio_0;
extern Struct_indrv_audio_0 D_808014A4_indrv_audio[];
extern Struct_indrv_audio_0 D_80801A4C_indrv_audio[];

void indrv_audio_playEvent(ActorMarker *marker, s32 id, s32 mode) {
    Struct_indrv_audio_0 *entry;

    entry = D_808014A4_indrv_audio; do {
        if (id == entry->id) {
            switch (mode) {
                case -3:
                    if (actorList_getFromMarker(marker)->unk7C_12) {
                        indrv_audio_playAtPosition(marker, -2, entry->sfx);
                    }
                    break;
                case -2:
                    indrv_audio_playGlobal(marker, entry->sfx);
                    break;
                case -4:
                    if (flag_getValue(FLAG0_00E_UNK)) {
                        indrv_audio_playAtPosition(marker, -1, entry->sfx);
                    }
                    break;
                default:
                    indrv_audio_playAtPosition(marker, mode, entry->sfx);
                    break;
            }
        }
        entry++;
    } while (entry != D_80801A4C_indrv_audio);
}

