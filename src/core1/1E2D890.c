#define MERGE_OWN_controller_getButtonFrames
#define MERGE_OWN_controller_getStick
#define MERGE_OWN_controller_getStartFramesIfReady
#include "threads.h"
#include "types.h"
#include "core1/1E2D890.h"

// .data
extern s32 D_8003F5F0;

// .bss
// Which slot each button's "frames held" counter lives in (see controller_update).
enum ButtonSlot {
    BUTTON_SLOT_A,
    BUTTON_SLOT_B,
    BUTTON_SLOT_C_LEFT,
    BUTTON_SLOT_C_DOWN,
    BUTTON_SLOT_C_UP,
    BUTTON_SLOT_C_RIGHT,
    BUTTON_SLOT_Z,
    BUTTON_SLOT_L,
    BUTTON_SLOT_R,
    BUTTON_SLOT_DPAD_UP,
    BUTTON_SLOT_DPAD_DOWN,
    BUTTON_SLOT_DPAD_LEFT,
    BUTTON_SLOT_DPAD_RIGHT,
    BUTTON_SLOT_START,
    BUTTON_SLOT_COUNT
};

// How many frames the L+R+B combo has been held (index 0; index 1 is the same for controller 1's copy).
typedef struct {
    s32 frames[2];
} ComboFrames;

// For each button slot: how many frames in a row it has been held (0 = not held).
typedef struct {
    s32 frames[BUTTON_SLOT_COUNT];
} ButtonHeldFrames;

// One controller's state for this frame.
typedef struct {
    u16 held;     // buttons down right now
    u16 previous; // buttons that were down last frame
    u16 pressed;  // buttons that went down this frame
    u16 released; // buttons that came up this frame
    f32 stick_x;  // analogue stick, scaled past the deadzone (about -1..1)
    f32 stick_y;
} ControllerState;
extern ComboFrames controller_comboFrames[4];
extern ButtonHeldFrames controller_heldFrames[4];
extern ControllerState controller_state[4];
extern ButtonHeldFrames controller_firstHeldFrames; // controller 1 again, from a copy taken at the start of the frame

// si_mesg
extern OSMesg D_80079B38;
// joy_mesg
extern OSMesg D_80079B3C;
// controllers
extern OSContPad controller_pads[4];
// another contpad?
extern OSContPad controller_firstPadCopy;
// si_mesg_queue
extern OSMesgQueue D_80079B60;
// joy_mesg_queue
extern OSMesgQueue D_80079B78;
// controller_statuses
extern OSContStatus controller_statuses[4];
extern volatile s32 D_80079BA0;
extern OSThread D_80079BA8;

// This should be much larger than 0x10 bytes. Maybe they had a second struct for threads that don't use
// SR_FR, since those will never save or load the odd float register values on context switch.
extern __OSThreadOddFpStorage D_80079D58;

// bitpattern
extern u8 D_80079D68;
extern u8 controller_connected[];
// joy_thread_stack
extern u64 D_80079D70[JOY_THREAD_STACK_SIZE / sizeof(u64)];

extern OSMesgQueue D_80079F70;
extern OSMesg D_80079F88[6];

extern u8 D_80079D69;
f32 controller_scaleStickAxis(s32, s32, s32);
s32 func_800A9CAC(void);
void game_requestSave(void);
s32 _glrecord_readController(OSContPad *, s32 *);
void time_setFrameCount(s32);
f32 rand_f(void);
void controller_readInput(void);
void controller_setSerialMode(s32 arg0);
void controller_unlockSerial(void);
void controller_clearState(void);
void controller_initSerialLock(void);
void controller_lockSerial(void);

extern s32 D_8007DB54;

// Scales a raw stick axis value to -80..80 past the deadzone, then to a float.
// The scale factor is hidden behind an anti-tamper value: 0xE955CCDD - D_8007DB54
// only gives the right float bits when the game's protection checks passed.
f32 controller_scaleStickAxis(s32 value, s32 deadzone, s32 max) {
    f32 scale;
    s32 bits;

    bits = 0xE955CCDD - D_8007DB54;
    scale = *(f32 *)&bits;
    if (value > 0) {
        value = (value > max) ? max : ((value < deadzone) ? deadzone : value);
        value = ((value - deadzone) * 80) / (max - deadzone);
    } else if (value < 0) {
        value = (value < -max) ? -max : ((value > -deadzone) ? -deadzone : value);
        value = ((value + deadzone) * 80) / (max - deadzone);
    }
    scale *= value;
    return scale;
}

// Copies how long A, B and the four C-buttons have been held (6 values).
void controller_getFaceButtons(s32 controller, s32 dst[6]) {
    ButtonHeldFrames *buttons = &controller_heldFrames[controller];

    dst[0] = buttons->frames[BUTTON_SLOT_A];
    dst[1] = buttons->frames[BUTTON_SLOT_B];
    dst[2] = buttons->frames[BUTTON_SLOT_C_LEFT];
    dst[3] = buttons->frames[BUTTON_SLOT_C_DOWN];
    dst[4] = buttons->frames[BUTTON_SLOT_C_UP];
    dst[5] = buttons->frames[BUTTON_SLOT_C_RIGHT];
}

// Same as controller_getFaceButtons, but for controller 1's start-of-frame copy.
void controller_getFirstFaceButtons(s32 controller, s32 dst[6]) {
    dst[0] = controller_firstHeldFrames.frames[BUTTON_SLOT_A];
    dst[1] = controller_firstHeldFrames.frames[BUTTON_SLOT_B];
    dst[2] = controller_firstHeldFrames.frames[BUTTON_SLOT_C_LEFT];
    dst[3] = controller_firstHeldFrames.frames[BUTTON_SLOT_C_DOWN];
    dst[4] = controller_firstHeldFrames.frames[BUTTON_SLOT_C_UP];
    dst[5] = controller_firstHeldFrames.frames[BUTTON_SLOT_C_RIGHT];
}

// How many frames the L+R+B combo has been held.
s32 controller_getComboFrames(s32 controller, s32 index) {
    return controller_comboFrames[controller].frames[index];
}

// Copies how long Z, L and R have been held (3 values).
void controller_getSideButtons(s32 controller, s32 dst[3]) {
    ButtonHeldFrames *buttons = &controller_heldFrames[controller];

    dst[0] = buttons->frames[BUTTON_SLOT_Z];
    dst[1] = buttons->frames[BUTTON_SLOT_L];
    dst[2] = buttons->frames[BUTTON_SLOT_R];
}

// Same as controller_getSideButtons, for controller 1's copy.
void controller_getFirstSideButtons(s32 controller, s32 dst[3]) {
    dst[0] = controller_firstHeldFrames.frames[BUTTON_SLOT_Z];
    dst[1] = controller_firstHeldFrames.frames[BUTTON_SLOT_L];
    dst[2] = controller_firstHeldFrames.frames[BUTTON_SLOT_R];
}

// How many frames Start has been held.
s32 controller_getStartFrames(s32 controller) {
    return controller_heldFrames[controller].frames[BUTTON_SLOT_START];
}

// Like controller_getStartFrames, but returns 0 until the first controller read has finished or if controller 1 has an error.
s32 controller_getStartFramesIfReady(s32 controller) {
    s32 start;

    if (D_80079D69 == 0 || controller_statuses[0].errno != 0) {
        return 0;
    }
    if (controller != 0) {
        start = controller_heldFrames[controller].frames[BUTTON_SLOT_START];
    } else {
        start = controller_firstHeldFrames.frames[BUTTON_SLOT_START];
    }
    return start;
}

// Copies how long each D-pad direction has been held (up, down, left, right).
void controller_getDpad(s32 controller, s32 dst[4]) {
    ButtonHeldFrames *buttons = &controller_heldFrames[controller];

    dst[0] = buttons->frames[BUTTON_SLOT_DPAD_UP];
    dst[1] = buttons->frames[BUTTON_SLOT_DPAD_DOWN];
    dst[2] = buttons->frames[BUTTON_SLOT_DPAD_LEFT];
    dst[3] = buttons->frames[BUTTON_SLOT_DPAD_RIGHT];
}

// Same as controller_getDpad, for controller 1's copy.
void controller_getFirstDpad(s32 controller, s32 dst[4]) {
    dst[0] = controller_firstHeldFrames.frames[BUTTON_SLOT_DPAD_UP];
    dst[1] = controller_firstHeldFrames.frames[BUTTON_SLOT_DPAD_DOWN];
    dst[2] = controller_firstHeldFrames.frames[BUTTON_SLOT_DPAD_LEFT];
    dst[3] = controller_firstHeldFrames.frames[BUTTON_SLOT_DPAD_RIGHT];
}

// Gets the analogue stick as two numbers (x, y), already scaled past the deadzone.
void controller_getStick(s32 controller, f32 dst[2]) {
    ControllerState *state = &controller_state[controller];

    dst[0] = state->stick_x;
    dst[1] = state->stick_y;
}

#define COUNT_BUTTON(buttons, slots, slot, mask) \
    if ((buttons) & (mask)) {                    \
        (slots).frames[slot]++;                  \
    } else {                                     \
        (slots).frames[slot] = 0;                \
    }

#define COUNT_ALL_BUTTONS(buttons, slots)                             \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_A, A_BUTTON)             \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_B, B_BUTTON)             \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_C_LEFT, L_CBUTTONS)      \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_C_DOWN, D_CBUTTONS)      \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_C_UP, U_CBUTTONS)        \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_C_RIGHT, R_CBUTTONS)     \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_Z, Z_TRIG)               \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_L, L_TRIG)               \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_R, R_TRIG)               \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_DPAD_UP, U_JPAD)         \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_DPAD_DOWN, D_JPAD)       \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_DPAD_LEFT, L_JPAD)       \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_DPAD_RIGHT, R_JPAD)      \
    COUNT_BUTTON(buttons, slots, BUTTON_SLOT_START, START_BUTTON)

// Once per frame: counts how long every button has been held, and works out the pressed/released buttons and the stick.
void controller_update(void) {
    s32 j;
    s32 i;
    OSPri priority;
    s32 recorded;
    s32 previous;

    priority = osGetThreadPri(&D_80079BA8);
    osSetThreadPri(&D_80079BA8, 0);
    controller_firstPadCopy.stick_x = controller_pads[0].stick_x;
    controller_firstPadCopy.stick_y = controller_pads[0].stick_y;
    controller_firstPadCopy.button = controller_pads[0].button;
    if (func_800A9CAC()) {
        if (_glrecord_readController(controller_pads, &recorded) == 0) {
            game_requestSave();
        } else {
            time_setFrameCount(recorded);
        }
    }
    rand_f();
    for (i = 0; i < 4; i++) {
        if (controller_pads[i].errno & CONT_NO_RESPONSE_ERROR) {
            controller_connected[i] = FALSE;
        } else {
            controller_connected[i] = TRUE;
        }
        if ((controller_pads[i].button & L_TRIG) && (controller_pads[i].button & R_TRIG)) {
            if (controller_pads[i].button & B_BUTTON) {
                controller_comboFrames[i].frames[0]++;
            } else {
                controller_comboFrames[i].frames[0] = 0;
            }
        } else {
            for (j = 0; j < 2; j++) {
                controller_comboFrames[i].frames[j] = 0;
            }
        }
        COUNT_ALL_BUTTONS(controller_pads[i].button, controller_heldFrames[i])
        if (i == 0) {
            COUNT_ALL_BUTTONS(controller_firstPadCopy.button, controller_firstHeldFrames)
            if ((controller_firstPadCopy.button & L_TRIG) && (controller_firstPadCopy.button & R_TRIG)) {
                if (controller_firstPadCopy.button & B_BUTTON) {
                    controller_comboFrames[i].frames[1]++;
                } else {
                    controller_comboFrames[i].frames[1] = 0;
                }
            }
        }
        previous = controller_state[i].held;
        controller_state[i].held = controller_pads[i].button;
        controller_state[i].pressed = controller_state[i].held & (0, (u16) ~previous);
        controller_state[i].released = ~controller_state[i].held & previous;
        controller_state[i].previous = previous;
        controller_state[i].stick_x = controller_scaleStickAxis(controller_pads[i].stick_x, 7, 59);
        controller_state[i].stick_y = controller_scaleStickAxis(controller_pads[i].stick_y, 7, 61);
    }
    D_80079D69 = TRUE;
    osSetThreadPri(&D_80079BA8, priority);
}

void controller_readInput(void) {
    controller_setSerialMode(0);
    if (controller_statuses[0].errno == 0) {
        osContGetReadData(controller_pads);
    }
}

void controller_runThreadLoop(void) {
    while (TRUE) {
        osRecvMesg(&D_80079B60, NULL, OS_MESG_BLOCK);
        if (D_80079BA0 == 1) {
            controller_readInput();
        }
        else {
            osSendMesg(&D_80079B78, NULL, OS_MESG_NOBLOCK);
        }
    }
}

// joy_thread_entry
void controller_threadMain(UNUSED void* arg0) {
    s32 eeprom_type = osEepromProbe(&D_80079B60);
    controller_clearState();
    gfxTask_enableContinuousTimer();
    //EEPROM Check that causes the no controller error
    if (eeprom_type < EEPROM_TYPE_16K) {
        controller_statuses[0].errno = 8;
    }
    controller_runThreadLoop();
}

// joy_init
void controller_initThread(void) {
    osCreateMesgQueue(&D_80079B60, &D_80079B38, 1);
    osCreateMesgQueue(&D_80079B78, &D_80079B3C, 1);
    thread_create(&D_80079BA8, &D_80079D58, THREAD_ID_JOY, controller_threadMain, NULL, &D_80079D70[JOY_THREAD_STACK_SIZE / sizeof(u64)], JOY_THREAD_PRI);
    osSetEventMesg(OS_EVENT_SI, &D_80079B60, &D_80079B38);
    osContInit(&D_80079B60, &D_80079D68, controller_statuses);
    osStartThread(&D_80079BA8);
}

// Controller 1's error code (8 = no controller / no response).
u8 controller_getError(void) {
    return controller_statuses[0].errno;
}

u8 controller_isConnected(s32 arg0) {
    return controller_connected[arg0];
}

void controller_startReadThread(void) {
    if (MQ_GET_COUNT(&D_80079F70) == 1) {
        controller_setSerialMode(1);
        osStopThread(&D_80079BA8);
        osContStartReadData(&D_80079B60);
        osStartThread(&D_80079BA8);
    }
}

void controller_clearState(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        controller_state[i].held = 0;
        controller_state[i].previous = 0;
        controller_state[i].pressed = 0;
        controller_state[i].released = 0;
        controller_state[i].stick_x = 0.0f;
        controller_state[i].stick_y = 0.0f;
        
        for (j = 0; j < (s32)ARRLEN(controller_comboFrames[i].frames); j++) {
            controller_comboFrames[i].frames[j] = 0;
        }
        
        for (j = 0; j < ARRLEN(controller_heldFrames[i].frames); j++) {
            controller_heldFrames[i].frames[j] = 0;
        }
    }
}

void controller_setButtonHeldFrames(s32 arg0, s32 arg1) {
    controller_heldFrames[arg0].frames[BUTTON_SLOT_Z] = arg1;
}

OSMesgQueue* controller_getSerialMesgQueue(void) {
    return &D_80079B78;
}

void controller_setSerialMode(s32 arg0) {
    s32 temp_a0;

    if (arg0 == 0) {
        controller_unlockSerial();
    } else {
        controller_lockSerial();
    }
    temp_a0 = __osDisableInt();
    if (arg0 != 0 || MQ_GET_COUNT(&D_80079F70) == 1) {
        D_80079BA0 = arg0;
    }
    __osRestoreInt(temp_a0);
}

OSContPad* controller_getFirstPad(void) {
    return &controller_firstPadCopy;
}

void controller_initSerialLock(void) {
    D_8003F5F0 = 1;
    osCreateMesgQueue(&D_80079F70, D_80079F88, ARRLEN(D_80079F88));
    osSendMesg(&D_80079F70, NULL, OS_MESG_NOBLOCK);
}

void controller_lockSerial(void) {
    if (D_8003F5F0 == 0) {
        controller_initSerialLock();
    }
    osRecvMesg(&D_80079F70, NULL, OS_MESG_BLOCK);
}

void controller_unlockSerial() {
    osSendMesg(&D_80079F70, NULL, OS_MESG_NOBLOCK);
}

// Turns the stick into an angle (-1 if centred), and optionally its strength (0..1).
s32 controller_getStickAngle(s32 controller, f32 *magnitude) {
    f32 stick[2];
    f32 dist;
    f32 angle;

    angle = -1.0f;
    controller_getStick(controller, stick);
    dist = sqrtf(stick[0] * stick[0] + stick[1] * stick[1]);
    if (dist != 0.0f) {
        angle = func_80013B70(stick[1], stick[0], dist);
    }
    if (magnitude != NULL) {
        *magnitude = (dist > 1.0f) ? 1.0f : dist;
    }
    return angle;
}

// How many frames the button in a given slot has been held (see enum ButtonSlot).
s32 controller_getButtonFrames(s32 controller, u32 index) {
    return controller_heldFrames[controller].frames[index];
}

// How many frames Z (0), L (1) or R (2) has been held.
s32 controller_getSideButtonFrames(s32 controller, s32 index) {
    return controller_heldFrames[controller].frames[BUTTON_SLOT_Z + index];
}

// How many frames a D-pad direction has been held: up (0), down (1), left (2), right (3).
s32 controller_getDpadFrames(s32 controller, s32 index) {
    return controller_heldFrames[controller].frames[BUTTON_SLOT_DPAD_UP + index];
}

// Non-zero if any of the given buttons (N64 button bits) is held right now.
s32 controller_isHeld(s32 controller, u16 mask) {
    return controller_state[controller].held & mask;
}

// Non-zero if any of the given buttons went down this frame.
s32 controller_isPressed(s32 controller, u16 mask) {
    return controller_state[controller].pressed & mask;
}

// Tells the N64 how many controller ports to read.
void controller_setChannels(s32 channels) {
    osContSetCh(channels);
}
