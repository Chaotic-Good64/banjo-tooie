#include "core2/anctrl.h"
#include "core2/1E64F00.h"

void anctrl_init(AnimCtrl *, s32);
void anctrl_releaseAnimation(AnimCtrl *);
void anctrl_resetAnimTimer(AnimCtrl *);
void anctrl_setTransitionDuration(AnimCtrl *, f32);
void anctrl_setTimeSource(AnimCtrl *, s32);
f32 time_getDelta(void);
f32 _glintrosyncDll_getTimeDelta(void);
s32 asset_isInflateEnabled(void);
void anim_startTransition(Animation *);
void anim_stopTransition(Animation *);
void anim_setTransitionMode(Animation *, s32);
void anctrl_updateSmoothTransition(AnimCtrl *);
void anctrl_updateLooping(AnimCtrl *);
void anctrl_updateSubrangeLoop(AnimCtrl *);
void anctrl_updateOnce(AnimCtrl *);
f32 anctrl_getTimeDelta(AnimCtrl *);
f32 anctrl_getDuration(AnimCtrl *);


f32 anctrl_getTimeDelta(AnimCtrl *this) {
    switch (this->unk1B_3) {
        case 0:
            return time_getDelta();
        case 1:
            return 0.033333f;
        case 2:
            return _glintrosyncDll_getTimeDelta();
        default:
            return time_getDelta();
    }
}

void anctrl_updateSmoothTransition(AnimCtrl *this) {
    Animation *anim;
    f32 t;

    if (this->smooth_transition) {
        anim = anctrl_getAnimation(this);
        t = anim_getTransitionProgress(anim);
        if (t < 1.0f) {
            t += anctrl_getTimeDelta(this) / this->unk10;
            if (t >= 1.0f) {
                anim_enableSmoothTransition(anim, 1);
                t = 1.0f;
            }
            anim_setTransitionProgress(anim, t);
        }
    }
}

void anctrl_updateLooping(AnimCtrl *this) {
    Animation *anim = anctrl_getAnimation(this);
    f32 delta;
    f32 timer;

    anctrl_updateSmoothTransition(this);
    this->unk0 = anim_getTimer(anim);
    delta = anctrl_getTimeDelta(this) / anctrl_getDuration(this);
    if (!this->unk1B_7) {
        delta = -delta;
    }
    timer = this->unk0 + delta;
    if (timer < 0.0f) {
        timer += 1.0f;
    }
    timer -= (s32)timer;
    anim_setTimer(anim, timer);
}

void anctrl_updateSubrangeLoop(AnimCtrl *this) {
    Animation *anim = anctrl_getAnimation(this);
    f32 delta;
    f32 timer;
    f32 range;
    f32 pos;

    anctrl_updateSmoothTransition(this);
    this->unk0 = anim_getTimer(anim);
    delta = anctrl_getTimeDelta(this) / anctrl_getDuration(this);
    if (!this->unk1B_7) {
        delta = -delta;
    }
    timer = this->unk0 + delta;
    if (this->subrange_end <= timer) {
        range = this->subrange_end - this->subrange_start;
        pos = (timer - this->subrange_start) / range;
        timer = this->subrange_start + (pos - (s32)pos) * range;
    }
    anim_setTimer(anim, timer);
}

void anctrl_updateOnce(AnimCtrl *this) {
    Animation *anim = anctrl_getAnimation(this);
    f32 timer;
    f32 delta;

    anctrl_updateSmoothTransition(this);
    this->unk0 = anim_getTimer(anim);
    delta = anctrl_getTimeDelta(this) / anctrl_getDuration(this);
    if (!this->unk1B_7) {
        delta = -delta;
    }
    timer = this->unk0 + delta;
    if (timer < 0.0f) {
        timer = 0.0f;
        anctrl_setPlaybackType(this, 3);
    } else if (this->subrange_end < timer || timer > 0.999999f) {
        if (this->subrange_end < timer) {
            timer = this->subrange_end;
        }
        if (timer > 0.999999f) {
            timer = 0.999999f;
        }
        anctrl_setPlaybackType(this, 3);
    } else {
        timer -= (s32)timer;
    }
    anim_setTimer(anim, timer);
}

AnimCtrl *anctrl_new(s32 arg0) {
    AnimCtrl *this = heap_alloc(anim_getSize() + 0x1C);

    anctrl_init(this, arg0);
    return this;
}

void anctrl_free(AnimCtrl *this) {
    anctrl_releaseAnimation(this);
    heap_free(this);
}
void anctrl_update(AnimCtrl *this) {
    switch (this->playback_type) {
        case 0:
            break;
        case 1:
            anctrl_updateOnce(this);
            anim_setTransitionMode(&this->animation, this->unk1B_2);
            break;
        case 2:
            anctrl_updateLooping(this);
            anim_setTransitionMode(&this->animation, this->unk1B_2);
            break;
        case 4:
            anctrl_updateSubrangeLoop(this);
            anim_setTransitionMode(&this->animation, this->unk1B_2);
            break;
        case 3:
            anctrl_updateSmoothTransition(this);
            anim_setTransitionMode(&this->animation, this->unk1B_2);
            break;
    }
}

AnimCtrl* anctrl_defrag(AnimCtrl* arg0)
{
    return defrag(arg0);
}
void anctrl_setIndex(AnimCtrl *this, AssetId index) {
    this->index = index;
}

Animation *anctrl_getAnimation(AnimCtrl *this) {
    return &this->animation;
}

void anctrl_setCallback(AnimCtrl *this, AnimationCallback arg1) {
    anim_setCallback(&this->animation, arg1);
}

void anctrl_setPlaybackSpeed(AnimCtrl *this, s32 arg1) {
    anim_setPlaybackSpeed(&this->animation, arg1);
}

void anctrl_reset(AnimCtrl *this) {
    this->playback_type = 2;
    this->unk1B_5 = TRUE;
    this->unk0 = 0.0f;
    this->start = 0.0f;
    anctrl_setSmoothTransition(this, TRUE);
    anctrl_setSubrange(this, 0.0f, 1.0f);
    anctrl_setDuration(this, 2.5678f);
    anctrl_setTransitionDuration(this, 0.2f);
    anctrl_setDirection(this, 1);
    anctrl_setTimeSource(this, asset_isInflateEnabled() ? 2 : 0);
}

void anctrl_resetAnimTimer(AnimCtrl *this) {
    if (this->unk1B_5) {
        if (this->unk1B_7 == 1) {
            anim_setTimer(&this->animation, 0.0f);
        } else {
            anim_setTimer(&this->animation, 0.999999f);
        }
    } else {
        anim_setTimer(&this->animation, this->start);
    }
    this->unk0 = anim_getTimer(&this->animation);
}

void anctrl_start(AnimCtrl *this) {
    if (this->smooth_transition && anim_getIndex(&this->animation)) {
        anim_startTransition(&this->animation);
        anim_setIndex(&this->animation, this->index);
        anctrl_resetAnimTimer(this);
        anim_setTransitionProgress(&this->animation, 0.0f);
    } else {
        anim_stopTransition(&this->animation);
        anim_setIndex(&this->animation, this->index);
        anctrl_resetAnimTimer(this);
        anim_setTransitionProgress(&this->animation, 1.0f);
    }
}

void anctrl_setAnimTimer(AnimCtrl *this, f32 arg1) {
    anim_setTimer(&this->animation, arg1);
}

void anctrl_setPlaybackType(AnimCtrl *this, s32 type) {
    this->playback_type = (u16)type;
    switch (type) {
        case 1:
        case 3:
            this->unk1B_2 = FALSE;
            break;
        case 2:
        case 4:
            this->unk1B_2 = TRUE;
            break;
        default:
            break;
    }
}

void anctrl_setDirection(AnimCtrl *this, s32 arg1) {
    this->unk1B_7 = arg1;
}

void anctrl_setSmoothTransition(AnimCtrl *this, s32 arg1) {
    this->smooth_transition = arg1;
}

void anctrl_setDuration(AnimCtrl *this, f32 duration) {
    this->duration = duration;
}

void anctrl_setTransitionDuration(AnimCtrl *this, f32 arg1) {
    this->unk10 = arg1;
}

void anctrl_setSubrange(AnimCtrl *this, f32 start, f32 end) {
    this->subrange_start = start - (s32)start;
    if (end != 1.0f) {
        this->subrange_end = end - (s32)end;
    } else {
        this->subrange_end = end;
    }
}

void anctrl_getSubrange(AnimCtrl *this, f32 *start, f32 *end) {
    *start = this->subrange_start;
    *end = this->subrange_end;
}

void anctrl_setStart(AnimCtrl *this, f32 start) {
    this->unk1B_5 = FALSE;
    this->start = start;
}

AssetId anctrl_getIndex(AnimCtrl *this) {
    return anim_getIndex(&this->animation);
}

s32 anctrl_getPlaybackType(AnimCtrl *this) {
    return this->playback_type;
}

s32 anctrl_isPlayingForward(AnimCtrl *this) {
    return this->unk1B_7;
}

s32 anctrl_getSmoothTransition(AnimCtrl *this) {
    return this->smooth_transition;
}

f32 anctrl_getDuration(AnimCtrl *this) {
    return this->duration;
}

f32 anctrl_getAnimTimer(AnimCtrl *this) {
    return anim_getTimer(&this->animation);
}

f32 anctrl_getPreviousTimer(AnimCtrl *this) {
    return this->unk0;
}

void anctrl_setPreviousTimer(AnimCtrl *this, f32 arg1) {
    this->unk0 = arg1;
}

void anctrl_setTimeSource(AnimCtrl *this, s32 arg1) {
    this->unk1B_3 = arg1;
}

void anctrl_updateAnimation(AnimCtrl *this) {
    anim_update(&this->animation);
}

s32 anctrl_isStopped(AnimCtrl *this) {
    return anctrl_getPlaybackType(this) == 3;
}

int anctrl_isAt(AnimCtrl *this, f32 timer) {
    f32 current = anim_getTimer(&this->animation);

    if (current == this->unk0) {
        return FALSE;
    }
    if (this->unk1B_7 == 1) {
        if (this->unk0 < current) {
            return this->unk0 <= timer && timer < current;
        } else {
            return this->unk0 <= timer || timer < current;
        }
    } else {
        if (current < this->unk0) {
            return timer <= this->unk0 && current < timer;
        } else {
            return timer <= this->unk0 || current < timer;
        }
    }
}

void anctrl_setTransitionMode(AnimCtrl *this, s32 arg1) {
    this->unk1B_2 = arg1;
}

s32 anctrl_getTransitionMode(AnimCtrl *this) {
    return this->unk1B_2;
}

s32 func_8008B4D4(AnimCtrl *this) {
    return func_8008C27C(&this->animation);
}

s32 anctrl_getStructSize(void) {
    return anim_getSize() + 0x1C;
}

void anctrl_init(AnimCtrl *this, s32 arg1) {
    anim_new(&this->animation, 1);
    this->playback_type = 0;
    this->index = 0;
    this->unk1B_5 = TRUE;
    this->unk0 = 0.0f;
    this->start = 0.0f;
    this->unk1B_3 = asset_isInflateEnabled() ? 2 : 0;
    this->unk1B_2 = TRUE;
    anctrl_setSubrange(this, 0.0f, 1.0f);
    anctrl_setDuration(this, 2.1234f);
    anctrl_setTransitionDuration(this, 0.2f);
    anctrl_setSmoothTransition(this, TRUE);
    anctrl_setDirection(this, 1);
}

void anctrl_releaseAnimation(AnimCtrl *this) {
    anim_release(&this->animation);
}
