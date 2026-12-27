#include "common.h"

typedef struct {
    s16 unk0; // first
    s16 unk2; // last
    s16 unk4; // number of channels
    s16 unk6;
} Struct_1EB9940;

// One animated channel: followed by its key frames.
typedef struct {
    u16 bone : 12;
    u16 type : 4;
    s16 count;
    s16 keys[1][2];
} AnimChannel_1EB9940;

f32 func_800E04C0(AnimChannel_1EB9940 *, f32, s32);
void func_800E084C(s32, f32 *, s32);
f32 animation_getTime(Struct_1EB9940 *, f32);

void animation_getBoneTransform(Struct_1EB9940 *this, f32 arg1, s32 bone, f32 *arg3) {
    AnimChannel_1EB9940 *channel;
    f32 time;
    s32 i;
    s32 found;
    s32 type;

    time = animation_getTime(this, arg1);
    arg3[0] = arg3[1] = arg3[2] = 0.0f;
    arg3[6] = arg3[7] = arg3[8] = 0.0f;
    arg3[3] = arg3[4] = arg3[5] = 1.0f;
    found = FALSE;
    channel = (AnimChannel_1EB9940 *) (this + 1);
    for (i = 0; i < this->unk4; i++) {
        type = channel->type;
        if (bone != channel->bone) {
            if (found) {
                return;
            }
        } else {
            found = TRUE;
            if (type >= 9) {
                type -= 9;
            }
            arg3[type] = func_800E04C0(channel, time, 0);
        }
        channel = (AnimChannel_1EB9940 *) channel->keys[channel->count];
    }
}

void animation_applyPose(Struct_1EB9940 *this, f32 arg1, s32 arg2, s32 arg3) {
    AnimChannel_1EB9940 *channel;
    f32 time;
    s32 i;
    s32 bone;
    s32 type;
    s32 range;
    s32 pad;
    f32 sp68[9];
    s32 pad2[3];

    time = animation_getTime(this, arg1);
    range = arg2 ? this->unk2 - this->unk0 : 0;
    channel = (AnimChannel_1EB9940 *) (this + 1);
    bone = 0;
    for (i = 0; i < this->unk4; i++) {
        if (bone != channel->bone) {
            if (bone != 0) {
                func_800E084C(arg3, sp68, bone);
            }
            bone = channel->bone;
            sp68[0] = sp68[1] = sp68[2] = 0.0f;
            sp68[3] = sp68[4] = sp68[5] = 1.0f;
            sp68[6] = sp68[7] = sp68[8] = 0.0f;
        }
        type = channel->type;
        if (type >= 9) {
            type -= 9;
        }
        sp68[type] = func_800E04C0(channel, time, range);
        channel = (AnimChannel_1EB9940 *) channel->keys[channel->count];
    }
    func_800E084C(arg3, sp68, bone);
}

void animation_getBoneValues(Struct_1EB9940 *this, f32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 *arg5) {
    AnimChannel_1EB9940 *channel;
    f32 time;
    s32 i;
    s32 count;
    s32 range;

    time = animation_getTime(this, arg1);
    count = 0;
    range = arg2 ? this->unk2 - this->unk0 : 0;
    channel = (AnimChannel_1EB9940 *) (this + 1);
    for (i = 0; i < this->unk4; i++) {
        if (channel->bone >= arg3 && arg4 >= channel->bone && channel->type == 7) {
            arg5[count++] = func_800E04C0(channel, time, range);
        }
        channel = (AnimChannel_1EB9940 *) channel->keys[channel->count];
    }
}

f32 animation_getTime(Struct_1EB9940 *this, f32 arg1) {
    return this->unk0 + arg1 * (this->unk2 - this->unk0);
}

s16 animation_getLastFrame(Struct_1EB9940 *r) {
    return r->unk2;
}

s16 animation_getFirstFrame(s16 *arg0) {
    return *arg0;
}

s32 animation_getFrameCount(Struct_1EB9940 *r) {
    return r->unk2 - r->unk0 + 1;
}

s16 func_800E0464(Struct_1EB9940 *r) {
    return r->unk4;
}

typedef struct {
    s16 unk0;
    s16 unk2;
} AnimFileBin_800E046C;

f32 animation_getNormalizedTime(AnimFileBin_800E046C *this, s32 arg1) {
    if (arg1 == this->unk2) {
        return 0.999999f;
    }
    return (f32) (arg1 - this->unk0) / (f32) (this->unk2 - this->unk0);
}

void func_800E04AC(s32 arg0) {
}
