#include "common.h"

s32 activePlayer_getCameraIndex(void);
void _ncbawaypoint_add(void *, f32 *, f32 *, f32);
void bacamera_getPosition(void *, f32 *);
void *camera_getPlayerCamera(s32);
s32 camera_getMode(s32 arg0);
void activePlayer_getCoords(f32 *);
int position_isWithinRangeOf(f32 *, f32, f32 *);
void func_80102EC0(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
void ml_getOffsetFromRotation(f32 *, f32 *, f32);
f32 ml_vec3f_dot_product(f32 *, f32 *);

void chcamwaypoint_init(u8 *self);
void chcamwaypoint_update(Actor *this);

ActorData D_80800130_chcamwaypoint = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1DD,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcamwaypoint_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chcamwaypoint_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2602,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chcamwaypoint_getActorData()
{
    return &D_80800130_chcamwaypoint;
}

void chcamwaypoint_init(u8 *self) {
    ml_getOffsetFromRotation((f32 *)(self + 0x18), (f32 *)(self + 0x44), 1.0f);
    *(f32 *)(self + 0x24) = ml_vec3f_dot_product((f32 *)(self + 4), (f32 *)(self + 0x18));
}

void chcamwaypoint_update(Actor *this) {
    void *path;
    s32 camera;
    f32 range;
    f32 position[3];

    camera = activePlayer_getCameraIndex();
    if (camera_getMode(camera) == 2) {
        path = camera_getPlayerCamera(camera);
        range = (s32)this->unk74_7 * 10;
        activePlayer_getCoords(position);
        if (!position_isWithinRangeOf(this->position, range, position)) {
            bacamera_getPosition(path, position);
            if (!position_isWithinRangeOf(this->position, range, position)) {
                return;
            }
        }
        _ncbawaypoint_add(path, this->position, &this->actorDataf[0], this->actorDataf[3]);
    }
}
