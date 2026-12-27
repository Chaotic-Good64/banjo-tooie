#include "common.h"

#include "ba/alarm.h"
#include "ba/playerstate.h"

#include "core2/1E75920.h"
#include "core2/1E9A960.h"
#include "core2/1ECA640.h"

s32 baalarm_get_size(void) {
    return sizeof(BaAlarm);
}

void baalarm_free(PlayerState *self) {
    if (self->alarm->id) {
        sfxsource_freeSfxsourceByIndex(self->alarm->id);
    }
    self->alarm->id = 0;
}

void baalarm_new(PlayerState *self) {
    self->alarm->id = sfxsource_new();
    sfxsource_setDistanceMode(self->alarm->id, 0);
    sfxSource_setunk43_7ByIndex(self->alarm->id, 2);
    sfxsource_setDistanceFalloff(self->alarm->id, 0);
    self->alarm->active = 1;
}

void baalarm_update(PlayerState *self, f32 arg1, f32 arg2) {
    f32 f20;
    f32 f22;
    f32 sp64[3];
    s32 s0;

    if (self->alarm->active == 0) {
        return;
    }

    player_getCoords(self, sp64);
    if (arg2 < 1.0f) {
        if (arg1 != arg2) {
            baalarm_setSoundState(self->alarm->id, 2);
            sfxsource_setPosition(self->alarm->id, sp64);
            sfxsource_setSfxId(self->alarm->id, 0x414);
            sfxsource_setVolume(self->alarm->id, 0x7FFF);
            sfxsource_play(self->alarm->id);
        }
    } else {
        f20 = 5.0f;
        s0 = 0;
        while(0.0f < f20){
            if(f20 <= arg1 && arg2 < f20){
            sfxsource_setPosition(self->alarm->id, sp64);
                sfxsource_setSfxId(self->alarm->id, (s0) ? 0x41C: 0x438);
                sfxsource_setVolume(self->alarm->id, 0x7FFF);
                baalarm_setSoundState(self->alarm->id, 3);
                sfxsource_play(self->alarm->id);
                break;
            }
            s0 ^= 1;
            f20 -= ml_map_f(f20, 0.0f, 5.0f, 0.1f, 0.25f);
        }
    }
}

void baalarm_setSoundState(u8 id, s32 arg1) {
    if (sfxsource_getState(id) != arg1){
        sfxsource_stop(id);
        sfxSource_setunk43_7ByIndex(id, arg1);
    }
}
