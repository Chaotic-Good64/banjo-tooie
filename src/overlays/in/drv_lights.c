#include "common.h"


void _sulights_fadeToColors(s32, s32 *, f32);
void _sulights_fadeToRange(s32, f32 *, f32);
void light_setColors(s32, s32 *);
void light_setEnabled(s32, s32);
void light_setRange(s32, f32 *);
Actor *actorList_getFromMarker(ActorMarker *);
void light_setPosition(s32, f32[3]);
void refPoints_getPosition(s32, s32, f32 *);


void indrv_lights_applyCommand(s32 arg0, s32 arg1, s32 arg2) {
    s32 unused[2];

    switch (arg0 & 0xFFFF) {
        case 0: {
            s32 color[3];

            color[0] = (arg1 & 0xFF000000) >> 24;
            color[1] = (arg1 & 0xFF0000) >> 16;
            color[2] = (arg1 & 0xFF00) >> 8;
            _sulights_fadeToColors((arg0 & 0xFFFF0000) >> 16, color, arg2 / 256.0f);
            break;
        }
        case 5: {
            s32 color[3];

            color[0] = (arg1 & 0xFF000000) >> 24;
            color[1] = (arg1 & 0xFF0000) >> 16;
            color[2] = (arg1 & 0xFF00) >> 8;
            light_setColors((arg0 & 0xFFFF0000) >> 16, color);
            break;
        }
        case 1:
            light_setEnabled((arg0 & 0xFFFF0000) >> 16, 1);
            break;
        case 2:
            light_setEnabled((arg0 & 0xFFFF0000) >> 16, 0);
            break;
        case 3: {
            f32 range[2];

            range[0] = (u32)(arg2 & 0xFFFF);
            range[1] = (u32)(arg1 & 0xFFFF);
            _sulights_fadeToRange((arg0 & 0xFFFF0000) >> 16, range, arg2 / 256.0f);
            break;
        }
        case 4: {
            f32 range[2];

            range[0] = (u32)(arg2 & 0xFFFF);
            range[1] = (u32)(arg1 & 0xFFFF);
            light_setRange((arg0 & 0xFFFF0000) >> 16, range);
            break;
        }
        case 6: {
            Actor *actor;
            s32 unused2;
            f32 position[3];

            actor = actorList_getFromMarker((ActorMarker *)arg1);
            if (!actor->unk7C_12 || arg2 == -1) {
                light_setPosition((arg0 & 0xFFFF0000) >> 16, actor->position);
            } else {
                refPoints_getPosition(((ActorMarker *)arg1)->unk4, arg2, position);
                light_setPosition((arg0 & 0xFFFF0000) >> 16, position);
            }
            break;
        }
    }
}
