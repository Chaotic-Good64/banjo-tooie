#include "common.h"

extern ActorData D_808001F8_chfireimp;
ActorData* chfireimp_getActorData()
{
    return &D_808001F8_chfireimp;
}
f32 *_sucoasterfly_getTimer(Actor *);
void actor_setCollisionScale(Actor *, f32);

void chfireimp_init(Actor *actor) {
    if (_sucoasterfly_init(actor, 4)) {
        *_sucoasterfly_getTimer(actor) = 3.4f;
    }
    actor_setCollisionScale(actor, 0.65f);
}

extern s32 D_80800240_chfireimp;
void _sucoasterfly_update(Actor *);
s32 timer_reachedZero_dupe(f32 *);
void camera_getTargetPosition(f32 *);
int position_isWithinRangeOf(f32 *, f32, f32[3]);
f32 rand_fBounded(f32, f32);
void _subaddieaudioquick_playSound(Actor *, f32[3], s32 *);

void chfireimp_update(Actor *this) {
    f32 *timer;
    s32 active;
    f32 sp1C[3];

    timer = _sucoasterfly_getTimer(this);
    active = TRUE;
    _sucoasterfly_update(this);
    switch (this->unk70_10) {
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        active = FALSE;
        break;
    }
    if (active && timer_reachedZero_dupe(timer)) {
        camera_getTargetPosition(sp1C);
        if (position_isWithinRangeOf(this->position, 1800.0f, sp1C)) {
            *timer = rand_fBounded(2.4f, 3.4f);
            _subaddieaudioquick_playSound(this, this->position, &D_80800240_chfireimp);
        }
    }
}
