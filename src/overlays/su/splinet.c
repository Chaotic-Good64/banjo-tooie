#include "common.h"
#include "gameflags.h"

void _mlspline_evaluateCubicPoints(f32, s32, f32 *, f32 *);
void _mlspline_evaluateCubicTangent(f32, s32, f32 *, f32 *);
void _mlspline_evaluateCubicValue(f32, s32, f32 *, f32 *);
s32 flag_getAndSetValue(s32, s32);
void flag_setValueFalse(s32);
void ml_unwrapAngleSequence_vec3f(s32, f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
f32 ml_vec3f_distance(f32 *, f32 *);
int ml_vec3f_is_within_range(f32 *, f32 *, f32);
f32 time_getDelta(void);

typedef struct {
    f32 unk0[3][3];
    f32 unk24[3];
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36[4];
    s16 unk3E[3];
    f32 unk44;
    f32 unk48;
    s16 unk4C;
    s16 unk4E;
    u8 unk50[1];
    u8 unk51;
    u8 unk52;
    u8 unk53;
    s32 unk54;
    u8 unk58;
} Struct_susplinet_620;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct_susplinet_620_out;

void susplinet_setPointFlags(Struct_susplinet_620 *spline, s32 index, s32 mask, s32 set);
s32 susplinet_hasPointFlag(Struct_susplinet_620 *spline, s32 index);
s32 susplinet_hasSegmentFlag(Struct_susplinet_620 *spline, s32 index);
void susplinet_setEventPoint(Struct_susplinet_620 *spline, s32 index, s32 set);
s32 susplinet_isAnglePoint(Struct_susplinet_620 *spline, s32 index);
s32 susplinet_isComplete(Struct_susplinet_620 *spline);
s32 susplinet_getEndTime(Struct_susplinet_620 *spline);
s32 susplinet_isWithinCurrentTimeRange(Struct_susplinet_620 *spline, f32 time);
s32 susplinet_isTimeInRange(Struct_susplinet_620 *spline, f32 time);
u8 susplinet_isSplineFlagSet(u8 *arg0);
void susplinet_getPoint(f32 (*points)[3], s32 index, f32 *dst);
f32 susplinet_getValue(u8 *arg0, s32 arg1);
f32 susplinet_getTime(u8 *arg0);
void susplinet_setTime(Struct_susplinet_620 *spline, f32 time);
void susplinet_setTimeCursor(u8 *arg0, f32 arg1);
void *susplinet_getTimeData(Struct_susplinet_620 *spline);
void *susplinet_getSpeedData(Struct_susplinet_620 *spline);
void *susplinet_getPointData(u8 *arg0, s32 arg1);
void *susplinet_getValueData(u8 *arg0, s32 arg1);
s16 susplinet_findSegment(Struct_susplinet_620 *spline, s16 time);
void susplinet_updateTime(Struct_susplinet_620 *arg0, f32 arg1, f32 arg2);
f32 susplinet_getSegment(Struct_susplinet_620 *arg0, Struct_susplinet_620_out *arg1, f32 arg2);
f32 susplinet_getDistanceFraction(Struct_susplinet_620 *spline, f32 time, Struct_susplinet_620_out *segment, f32 (*points)[3]);
void susplinet_updateValues(Struct_susplinet_620 *spline, f32 time);
void susplinet_update(Struct_susplinet_620 *spline);
void susplinet_initDataOffsets(Struct_susplinet_620 *spline);
s32 susplinet_getChannelSize(s32 arg0, s32 arg1);
void susplinet_init(Struct_susplinet_620 *arg0, s32 arg1, s32 arg2, s32 arg3);

void susplinet_setPointFlags(Struct_susplinet_620 *spline, s32 index, s32 mask, s32 set) {
    s16 *flags = (s16 *)((u8 *)spline + spline->unk32);

    if (set) {
        flags[index] |= mask;
    } else if (flags[index] & mask) {
        flags[index] -= mask;
    }
}

s32 susplinet_hasPointFlag(Struct_susplinet_620 *spline, s32 index) {
    s16 *flags = (s16 *)((u8 *)spline + spline->unk32);

    return flags[index] & 4;
}

s32 susplinet_hasSegmentFlag(Struct_susplinet_620 *spline, s32 index) {
    s16 *flags = (s16 *)((u8 *)spline + spline->unk32);

    return flags[index] & 2;
}

void susplinet_setEventPoint(Struct_susplinet_620 *spline, s32 index, s32 set) {
    u8 *flags = &spline->unk50[index / 8];

    if (set) {
        *flags |= 1 << (index & 7);
    } else {
        *flags &= ~(1 << (index & 7));
    }
}

s32 susplinet_isAnglePoint(Struct_susplinet_620 *spline, s32 index) {
    return (spline->unk50[index / 8] & (1 << (index & 7))) ? 1 : 0;
}

s32 susplinet_isComplete(Struct_susplinet_620 *spline) {
    s16 *times = (s16 *)((u8 *)spline + spline->unk30);

    return spline->unk44 >= times[spline->unk4E - 1];
}

s32 susplinet_getEndTime(Struct_susplinet_620 *spline) {
    s16 *times = (s16 *)((u8 *)spline + spline->unk30);

    return times[spline->unk4E - 1];
}

s32 susplinet_isWithinCurrentTimeRange(Struct_susplinet_620 *spline, f32 time) {
    if (spline->unk48 <= time && time < time_getDelta() * 100.0f + spline->unk44) {
        return 1;
    }
    return 0;
}

s32 susplinet_isTimeInRange(Struct_susplinet_620 *spline, f32 time) {
    if (spline->unk48 <= time && time < spline->unk44) {
        return 1;
    }
    return 0;
}

u8 susplinet_isSplineFlagSet(u8 *arg0) {
    return *(u8 *)(arg0 + 0x53);
}

void susplinet_getPoint(f32 (*points)[3], s32 index, f32 *dst) {
    ml_vec3f_copy(dst, points[index]);
}

f32 susplinet_getValue(u8 *arg0, s32 arg1) {
    return ((f32 *)(arg0 + 0x24))[arg1];
}

f32 susplinet_getTime(u8 *arg0) {
    return *(f32 *)(arg0 + 0x44);
}

void susplinet_setTime(Struct_susplinet_620 *spline, f32 time) {
    s32 end = susplinet_getEndTime(spline);

    if (time < 0.0f) {
        time = 0.0f;
    }
    if (spline->unk54 & 2) {
        while (end < time) {
            time -= end;
        }
    }
    spline->unk44 = time;
}

void susplinet_setTimeCursor(u8 *arg0, f32 arg1) {
    *(f32 *)(arg0 + 0x48) = arg1;
}

void *susplinet_getTimeData(Struct_susplinet_620 *spline) {
    return (void *)((s32)spline + spline->unk30);
}

void *susplinet_getSpeedData(Struct_susplinet_620 *spline) {
    return (void *)((s32)spline + spline->unk34);
}

void *susplinet_getPointData(u8 *arg0, s32 arg1) {
    return ((s16 *)(arg0 + 0x36))[arg1] + arg0;
}

void *susplinet_getValueData(u8 *arg0, s32 arg1) {
    return ((s16 *)(arg0 + 0x3E))[arg1] + arg0;
}

s16 susplinet_findSegment(Struct_susplinet_620 *spline, s16 time) {
    s16 *times = (s16 *)((u8 *)spline + spline->unk30);
    s16 index = spline->unk4C;

    while (time < times[index] && index > 0) {
        index--;
    }
    while (time > times[index + 1] && index < spline->unk4E - 1) {
        index++;
    }
    spline->unk4C = index;
    return index;
}

void susplinet_updateTime(Struct_susplinet_620 *arg0, f32 arg1, f32 arg2) {
    s16 *sp24;
    s16 *sp20;
    s16 pad;
    s16 temp_v1;
    s16 temp_a0;

    sp24 = (s16 *) ((s32) arg0 + arg0->unk30);
    sp20 = (s16 *) ((s32) arg0 + arg0->unk32);
    temp_v1 = susplinet_findSegment(arg0, arg1);
    temp_v1++;
    temp_a0 = temp_v1 + 1;
    if (temp_a0 >= arg0->unk4E) {
        susplinet_setTime(arg0, arg2);
        return;
    }
    if (sp24[temp_v1] != sp24[temp_a0]) {
        susplinet_setTime(arg0, arg2);
        return;
    }
    if (arg2 < sp24[temp_v1]) {
        susplinet_setTime(arg0, arg2);
        return;
    }
    if (sp20[temp_v1] & 1) {
        if (!flag_getAndSetValue(FLAG2_644_UNK, FALSE)) {
            susplinet_setTime(arg0, sp24[temp_v1]);
        } else {
            susplinet_setTime(arg0, sp24[temp_a0] + 1);
        }
        return;
    }
    susplinet_setTime(arg0, arg2);
}

f32 susplinet_getSegment(Struct_susplinet_620 *arg0, Struct_susplinet_620_out *arg1, f32 arg2) {
    s32 pad;
    s16 *sp28;

    sp28 = (s16 *) ((s32) arg0 + arg0->unk30);
    arg1->unk2 = susplinet_findSegment(arg0, (s32) arg2);
    arg1->unk0 = arg1->unk2 - 1;
    arg1->unk4 = arg1->unk2 + 1;
    if (!(arg0->unk54 & 2)) {
        if (arg1->unk4 >= arg0->unk4E) {
            arg1->unk4 = arg0->unk4E - 1;
        }
        arg1->unk6 = arg1->unk4 + 1;
        if (arg1->unk6 >= arg0->unk4E) {
            arg1->unk6 = arg0->unk4E - 1;
        }
        if (arg1->unk0 < 0) {
            arg1->unk0 = 0;
        }
    } else {
        if (arg1->unk4 >= arg0->unk4E) {
            arg1->unk4 = arg1->unk4 - arg0->unk4E + 1;
        }
        arg1->unk6 = arg1->unk4 + 1;
        if (arg1->unk6 >= arg0->unk4E) {
            arg1->unk6 = arg1->unk6 - arg0->unk4E + 1;
        }
        if (arg1->unk0 < 0) {
            arg1->unk0 = arg1->unk0 + arg0->unk4E - 1;
        }
    }
    if (susplinet_hasPointFlag(arg0, arg1->unk2)) {
        arg1->unk0 = arg1->unk2;
    }
    if (susplinet_hasSegmentFlag(arg0, arg1->unk4)) {
        arg1->unk6 = arg1->unk4;
    }
    return ml_map_f(arg2, sp28[arg1->unk2], sp28[arg1->unk4], 0.333f, 0.666f);
}

f32 susplinet_getDistanceFraction(Struct_susplinet_620 *spline, f32 time, Struct_susplinet_620_out *segment, f32 (*points)[3]) {
    s16 *times;
    s16 *speeds;
    s32 i;
    f32 lengths[30];
    s32 pad1;
    f32 position[3];
    f32 previous[3];
    f32 distance;
    f32 middleSpeed;
    f32 endSpeed;
    f32 startSpeed;
    f32 duration;
    f32 part;
    f32 fraction;
    f32 speed;
    f32 base;
    s32 pad2[2];
    s32 j;

    times = (s16 *)((u8 *)spline + spline->unk30);
    speeds = (s16 *)((u8 *)spline + spline->unk34);
    if (time >= times[segment->unk4]) {
        return 0.666f;
    }
    if (time <= times[segment->unk2]) {
        return 0.333f;
    }
    if (ml_vec3f_is_within_range(points[1], points[2], 25.0f)) {
        return ml_map_f(time, times[segment->unk2], times[segment->unk4], 0.333f, 0.666f);
    }
    for (i = 0; i < 30; i++) {
        _mlspline_evaluateCubicPoints(ml_map_f(i, 0.0f, 29.0f, 0.333f, 0.666f), 4, points[0], position);
        if (i > 0) {
            lengths[i] = lengths[i - 1] + ml_vec3f_distance(previous, position);
        } else {
            lengths[i] = 0.0f;
        }
        ml_vec3f_copy(previous, position);
    }
    startSpeed = speeds[segment->unk2] * 0.01f;
    endSpeed = speeds[segment->unk4] * 0.01f;
    duration = (f32)times[segment->unk4] - times[segment->unk2];
    middleSpeed = (lengths[29] * 4.0f / duration - startSpeed - endSpeed) * 0.5f;
    fraction = ml_map_f(time, times[segment->unk2], times[segment->unk4], 0.0f, 1.0f);
    if (fraction < 0.5f) {
        speed = ml_map_f(time, times[segment->unk2], times[segment->unk2] + 0.5f * duration, startSpeed, middleSpeed);
        part = ml_map_f(time, times[segment->unk2], times[segment->unk2] + 0.5f * duration, 0.0f, 1.0f);
        base = startSpeed;
    } else {
        speed = ml_map_f(time, times[segment->unk2] + 0.5f * duration, times[segment->unk4], middleSpeed, endSpeed);
        part = ml_map_f(time, times[segment->unk2] + 0.5f * duration, times[segment->unk4], 0.0f, 1.0f);
        base = middleSpeed;
    }
    if (speed < base) {
        distance = (base + speed) * 0.25f * duration * part;
    } else {
        distance = (speed + base) * 0.25f * duration * part;
    }
    if (fraction >= 0.5f) {
        distance += 0.25f * duration * (startSpeed + middleSpeed);
    }
    for (j = 0; j < 28 && lengths[j + 1] < distance; j++) {
    }
    return ml_map_f(ml_map_f(distance, lengths[j], lengths[j + 1], j * (1.0f / 29.0f), (j + 1) * (1.0f / 29.0f)), 0.0f, 1.0f, 0.333f, 0.666f);
}

void susplinet_updateValues(Struct_susplinet_620 *spline, f32 time) {
    s16 *speeds;
    s16 *times;
    f32 *points[4];
    f32 *values[3];
    s32 i;
    Struct_susplinet_620_out segment;
    f32 fraction;
    f32 value[4];
    f32 point[4][3];
    s32 index0;
    s32 index1;
    s32 index2;
    s32 index3;

    speeds = (s16 *)((u8 *)spline + spline->unk34);
    times = (s16 *)((u8 *)spline + spline->unk30);
    if (time > times[spline->unk4E - 1]) {
        time = times[spline->unk4E - 1];
    } else if (time < times[0]) {
        time = times[0];
    }
    for (i = 0; i < spline->unk51; i++) {
        points[i] = (f32 *)(spline->unk36[i] + (s32)spline);
    }
    for (i = 0; i < spline->unk52; i++) {
        values[i] = (f32 *)(spline->unk3E[i] + (s32)spline);
    }
    if (spline->unk4E < 4) {
        return;
    }
    fraction = susplinet_getSegment(spline, &segment, time);
    if (segment.unk0 != segment.unk2 && times[segment.unk0] == times[segment.unk2] && susplinet_isTimeInRange(spline, times[segment.unk2])) {
        spline->unk53 = 1;
    } else {
        spline->unk53 = 0;
    }
    index0 = segment.unk0 * 3;
    index1 = segment.unk2 * 3;
    index2 = segment.unk4 * 3;
    index3 = segment.unk6 * 3;
    for (i = 0; i < spline->unk51; i++) {
        ml_vec3f_copy(point[0], points[i] + index0);
        ml_vec3f_copy(point[1], points[i] + index1);
        ml_vec3f_copy(point[2], points[i] + index2);
        ml_vec3f_copy(point[3], points[i] + index3);
        if (i == 0 && speeds[0] != -1) {
            fraction = susplinet_getDistanceFraction(spline, time, &segment, point);
        }
        if (susplinet_isAnglePoint(spline, i)) {
            ml_unwrapAngleSequence_vec3f(4, point[0]);
        }
        _mlspline_evaluateCubicPoints(fraction, 4, point[0], spline->unk0[i]);
        if (i == 0) {
            _mlspline_evaluateCubicTangent(fraction, 4, point[0], spline->unk0[i + 2]);
        }
    }
    for (i = 0; i < spline->unk52; i++) {
        value[0] = values[i][segment.unk0];
        value[1] = values[i][segment.unk2];
        value[2] = values[i][segment.unk4];
        value[3] = values[i][segment.unk6];
        _mlspline_evaluateCubicValue(fraction, 4, value, &spline->unk24[i]);
    }
}

void susplinet_update(Struct_susplinet_620 *spline) {
    spline->unk58 = 1;
    susplinet_updateValues(spline, spline->unk44);
    spline->unk58 = 0;
}

void susplinet_initDataOffsets(Struct_susplinet_620 *spline) {
    s32 offset = 0x5C;
    s32 i;

    spline->unk30 = offset;
    offset += spline->unk4E * 2;
    spline->unk32 = offset;
    offset += spline->unk4E * 2;
    for (i = 0; i < spline->unk51; i++) {
        spline->unk36[i] = offset;
        offset += spline->unk4E * 12;
    }
    for (i = 0; i < spline->unk52; i++) {
        spline->unk3E[i] = offset;
        offset += spline->unk4E * 4;
    }
    spline->unk34 = offset;
}

s32 susplinet_getChannelSize(s32 arg0, s32 arg1) {
    return (arg0 * 0xC) + (arg1 * 4) + 6;
}

s32 susplinet_getSize(volatile int arg0, s32 arg1, s32 arg2)
{
  int new_var3;
  s32 new_var;
  unsigned long new_var2;
  new_var2 = arg1;
  new_var = susplinet_getChannelSize(new_var2, arg2);
  new_var3 = arg0 * new_var;
  return new_var3 + 0x5C;
}

void susplinet_init(Struct_susplinet_620 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 *a;
    s16 *b;
    s32 i;

    arg0->unk4E = arg1;
    arg0->unk51 = arg2;
    arg0->unk52 = arg3;
    arg0->unk50[0] = 0;
    arg0->unk4C = 0;
    arg0->unk58 = 0;
    arg0->unk44 = 0.0f;
    arg0->unk48 = 0.0f;
    susplinet_initDataOffsets(arg0);
    a = (s16 *)((u8 *)arg0 + arg0->unk32);
    b = (s16 *)((u8 *)arg0 + arg0->unk34);
    for (i = 0; i < arg1; i++) {
        a[i] = 0;
        b[i] = -1;
    }
    flag_setValueFalse(FLAG2_644_UNK);
}
