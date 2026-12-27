#include "core1/1E2F380.h"
#include "threads.h"

// One controller's Rumble Pak.
typedef struct {
    s32 detected;   // osMotorInit succeeded
    s32 ready;      // motor can be used
    s32 motor_on;   // motor currently spinning
    f32 duration;   // how long the current rumble lasts (seconds)
    f32 elapsed;    // how long it has been running
    f32 start_strength; // 0..1, strength at the start of the rumble
    f32 end_strength;   // 0..1, strength at the end (the sum decides which rumble wins)
    OSPfs pfs;      // the N64 library's handle for the pak
} RumblePak; // size 0x84

#define RUMBLE_THREAD_STACK_SIZE 0x180
#define RUMBLE_THREAD_PRI 25

u8 controller_isConnected(s32);
OSMesgQueue *controller_getSerialMesgQueue(void);
void vi_registerHandler(OSMesgQueue *queue, OSMesg mesg);
void rumble_threadMain(void *);
OSMesgQueue rumble_viQueue;
OSMesg D_8007AF08[1];
OSMesgQueue *D_8007AF0C;
OSThread rumble_thread;
__OSThreadOddFpStorage D_8007B0C0;
u64 rumble_stack[RUMBLE_THREAD_STACK_SIZE / sizeof(u64)];
RumblePak rumble_paks[4];
f32 time_getDelta(void);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
s32 func_800A9CAC(void);
void controller_setSerialMode(s32);
// Asks controller i to rumble for `duration` seconds. A new rumble replaces the current one if forced, if the current one is nearly over, or if it is at least as strong.
void rumble_request(s32, f32, f32, f32, s32);
void timedFunc_set_4(f32 delay, void *callback, s32 arg0, s32 arg1, s32 arg2, s32 arg3); // call `callback` after `delay` seconds

// Rumble values are passed to delayed calls as fixed-point numbers (x 2^19).
#define RUMBLE_FIXED(x) ((s32)((x) * 524288.0f))

// One point of a rumble curve.
typedef struct {
    f32 time;
    f32 strength;
} RumblePoint;

// Turns on controller i's Rumble Pak motor (if the pak is working).
void rumble_start(s32 i) {
    RumblePak *pak = &rumble_paks[i];

    if (pak->ready) {
        controller_setSerialMode(4);
        pak->ready = osMotorStart(&pak->pfs) == 0;
        controller_setSerialMode(0);
    }
}

// Turns off controller i's Rumble Pak motor.
void rumble_stop(s32 i) {
    RumblePak *pak = &rumble_paks[i];

    if (pak->ready) {
        controller_setSerialMode(4);
        pak->ready = osMotorStop(&pak->pfs) == 0;
        controller_setSerialMode(0);
    }
}

// Tries to set up controller i's Rumble Pak again if it isn't ready.
void rumble_initIfNotReady(s32 i) {
    RumblePak *pak = &rumble_paks[i];

    if (!pak->ready) {
        controller_setSerialMode(4);
        pak->ready = osMotorInit(D_8007AF0C, &pak->pfs, i) == 0;
        controller_setSerialMode(0);
    }
}

// Checks whether controller i has a Rumble Pak plugged in.
void rumble_detect(s32 i) {
    RumblePak *pak;

    if (controller_isConnected(i)) {
        controller_setSerialMode(4);
        pak = &rumble_paks[i];
        pak->detected = osMotorInit(D_8007AF0C, &pak->pfs, i) == 0;
        controller_setSerialMode(0);
    }
}

// The rumble thread: once per screen refresh, turns each motor on or off so that the pulses give the wanted strength.
void rumble_threadMain(void *arg0) {
    s32 i;
    s32 wasOn;
    s32 period;
    f32 strength;
    static s32 D_8007B4E0; // counts screen refreshes

    while (TRUE) {
        osRecvMesg(&rumble_viQueue, NULL, OS_MESG_BLOCK);
        D_8007B4E0++;
        if ((D_8007B4E0 & 0xF) == 0) {
            rumble_detect((D_8007B4E0 >> 4) & 3);
        }
        for (i = 0; i < 4; i++) {
            if (!rumble_paks[i].detected) {
                continue;
            }
            if (!rumble_paks[i].ready && (D_8007B4E0 % 60) == 0) {
                rumble_initIfNotReady(i);
            }
            wasOn = rumble_paks[i].motor_on;
            if (rumble_paks[i].elapsed != rumble_paks[i].duration) {
                strength = ml_map_f(rumble_paks[i].elapsed, 0.0f, rumble_paks[i].duration, rumble_paks[i].start_strength, rumble_paks[i].end_strength);
                period = (1 - strength) * 8.0f + 1.0f;
                if (period < 2) {
                    rumble_paks[i].motor_on = period || strength > 0.0f;
                } else {
                    rumble_paks[i].motor_on = (D_8007B4E0 % period) == 0;
                }
            } else {
                rumble_paks[i].motor_on = FALSE;
            }
            if (wasOn != rumble_paks[i].motor_on && !func_800A9CAC()) {
                if (rumble_paks[i].motor_on) {
                    rumble_start(i);
                } else {
                    rumble_stop(i);
                }
            }
        }
    }
}

// rumble_play, taking fixed-point numbers (divided by 2^19).
void rumble_playFixed(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    rumble_play(arg0, arg1 / 524288.0f, arg2 / 524288.0f, arg3 / 524288.0f);
}

// Advances every Rumble Pak's timer by this frame's time.
void rumble_updateTimers(void) {
    f32 dt;
    s32 i;

    dt = time_getDelta();
    for (i = 0; i < ARRLEN(rumble_paks); i++) {
        if (rumble_paks[i].detected) {
            rumble_paks[i].elapsed = MIN(rumble_paks[i].duration, rumble_paks[i].elapsed + dt);
        }
    }
}

// Detects Rumble Paks on all 4 controllers and starts the rumble thread (woken every screen refresh).
void rumble_init(void) {
    s32 i;
    s32 ret;

    controller_setSerialMode(4);
    D_8007AF0C = controller_getSerialMesgQueue();
    for (i = 0; i < ARRLEN(rumble_paks); i++) {
        ret = osPfsInit(D_8007AF0C, &rumble_paks[i].pfs, i);
        if (ret == PFS_ERR_ID_FATAL || ret == PFS_ERR_DEVICE) {
            ret = osMotorInit(D_8007AF0C, &rumble_paks[i].pfs, i);
        }
        rumble_paks[i].ready = rumble_paks[i].detected = ret == 0;
    }
    controller_setSerialMode(0);
    osCreateMesgQueue(&rumble_viQueue, D_8007AF08, ARRLEN(D_8007AF08));
    thread_create(&rumble_thread, &D_8007B0C0, 8, rumble_threadMain, NULL, &rumble_stack[RUMBLE_THREAD_STACK_SIZE / sizeof(u64)], RUMBLE_THREAD_PRI);
    osStartThread(&rumble_thread);
    vi_registerHandler(&rumble_viQueue, NULL);
}

void func_8001862C(void) {
}

// Sets up and stops every working Rumble Pak (up to 3 tries each).
void rumble_stopAll(void) {
    s32 i;
    s32 j;

    for (i = 0; i < ARRLEN(rumble_paks); i++) {
        OSPfs *pfs = &rumble_paks[i].pfs;

        if (rumble_paks[i].ready) {
            controller_setSerialMode(4);
            j = 0;
            rumble_paks[i].ready = osMotorInit(D_8007AF0C, pfs, i) == 0;
            for (; j < 3 && rumble_paks[i].ready; j++) {
                rumble_paks[i].ready = osMotorStop(pfs) == 0;
            }
            controller_setSerialMode(0);
        }
    }
}

void rumble_request(s32 i, f32 arg1, f32 arg2, f32 duration, s32 force) {
    RumblePak *pak;

    if (duration != 0) {
        pak = &rumble_paks[i];
        if (pak->detected) {
            if (force || !(0.1f < pak->duration - pak->elapsed) || !(arg1 + arg2 < pak->end_strength + pak->start_strength)) {
                pak->duration = duration;
                pak->start_strength = arg1;
                pak->elapsed = 0.0f;
                pak->end_strength = arg2;
            }
        }
    }
}

// Rumble request (normal priority).
void rumble_play(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    rumble_request(arg0, arg1, arg2, arg3, 0);
}

// Rumble request that always replaces the current rumble.
void rumble_playForced(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    rumble_request(arg0, arg1, arg2, arg3, 1);
}

// Rumble with the same value for both pattern numbers.
void rumble_playEven(s32 arg0, f32 arg1, f32 arg2) {
    rumble_play(arg0, arg1, arg1, arg2);
}

// Plays a rumble "shape": rise to `peak`, fall to `hold`, hold it, then fade out (times in seconds).
void rumble_playEnvelope(s32 i, f32 peak, f32 hold, f32 rise_time, f32 fall_time, f32 hold_time, f32 fade_time) {
    if (rumble_paks[i].detected) {
        timedFunc_set_4(0.0f, rumble_playFixed, i, 0, RUMBLE_FIXED(peak), RUMBLE_FIXED(rise_time));
        timedFunc_set_4(rise_time, rumble_playFixed, i, RUMBLE_FIXED(peak), RUMBLE_FIXED(hold), RUMBLE_FIXED(fall_time));
        timedFunc_set_4(rise_time + fall_time, rumble_playFixed, i, RUMBLE_FIXED(hold), RUMBLE_FIXED(hold), RUMBLE_FIXED(hold_time));
        timedFunc_set_4(rise_time + fall_time + hold_time, rumble_playFixed, i, RUMBLE_FIXED(hold), 0, RUMBLE_FIXED(fade_time));
    }
}

// Plays a rumble that follows a list of (time, strength) points, scaled by time_scale and strength_scale.
void rumble_playCurve(s32 i, RumblePoint *points, s16 count, f32 time_scale, f32 strength_scale) {
    s32 n;
    f32 start;
    f32 end;
    f32 from;
    f32 to;

    if (rumble_paks[i].detected) {
        for (n = 0; n < count - 1; n++) {
            start = points[n].time * time_scale;
            end = points[n + 1].time * time_scale;
            from = points[n].strength * strength_scale;
            to = points[n + 1].strength * strength_scale;
            timedFunc_set_4(start, rumble_playFixed, i, RUMBLE_FIXED(from), RUMBLE_FIXED(to), RUMBLE_FIXED(end - start));
        }
    }
}
