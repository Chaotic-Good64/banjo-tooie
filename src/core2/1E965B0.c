#include "core2/1E965B0.h"

#include "ba/playerstate.h"
#include "memory.h"


typedef struct {
    u32 timestamp : 31;
    u32 pressed : 1;
} ButtonState;

typedef struct {
    ButtonState data[BUTTON_COUNT];
} ButtonData;

// This array holds the timestamps for each button. The first
// array holds the timestamp that each button was last released and the
// second array holds the timestamp that each button was last pressed.
// The timestamps are encoded as the value of counter when the button's state changed,
// left shifted by 1, and the lowest bit is used to encode whether the button is released (0) or pressed (1).
#define GET_BUTTON_DATA(x) ((ButtonData*)&(x)[1])

// This holds the current analog stick values for the two joystick axes.
#define GET_ANALOG_STICK_VALUES(x) ((f32*)&GET_BUTTON_DATA(x)[(x)->history_len])

static ButtonData* __get_button_data_ptr(InputHistory* arg0, s32 arg1) {
    return &GET_BUTTON_DATA(arg0)[arg1];
}

static f32* __get_stick_data_ptr(InputHistory* arg0) {
    return GET_ANALOG_STICK_VALUES(arg0);
}

// Which controller port this history reads from.
u8 inputHistory_getControllerIndex(InputHistory* arg0) {
    return arg0->controller_index;
}

// Was the button down, looking back a number of changes in its history?
s32 inputHistory_wasDownChangesAgo(InputHistory* arg0, ButtonId button, s32 arg2) {
    arg2 = arg0->history_len - arg2;
    arg2 += arg0->latest[button];
    arg2 %= arg0->history_len;
    
    return __get_button_data_ptr(arg0, arg2)->data[button].pressed;
}

// How many frames a past (or the current, if 0) up/down state of a button lasted.
u32 inputHistory_getStateLengthChangesAgo(InputHistory* arg0, ButtonId button, s32 arg2) {
    s32 temp_a3;
    u32 start_time;
    u32 end_time;

    temp_a3 = arg2;

    // Needed for matching.
    do {} while (0);

    arg2 = arg0->history_len - arg2;
    arg2 += arg0->latest[button];
    arg2 %= arg0->history_len;
    
    start_time = __get_button_data_ptr(arg0, arg2)->data[button].timestamp;
    if (temp_a3 == 0) {
        end_time = arg0->counter;
    } else {
        end_time = __get_button_data_ptr(arg0, (arg2 + 1) % arg0->history_len)->data[button].timestamp;
    }
    
    return end_time - start_time;
}

// Is the button down right now?
s32 inputHistory_isDown(InputHistory* arg0, ButtonId button) {
    return __get_button_data_ptr(arg0, arg0->latest[button])->data[button].pressed;
}

// Frames since the button was let go (0 while it is held).
s32 inputHistory_framesSinceReleased(InputHistory* arg0, ButtonId button) {
    ButtonData* temp_v0;

    temp_v0 = __get_button_data_ptr(arg0, arg0->latest[button]);
    if (temp_v0->data[button].pressed) {
        return 0;
    }
    return arg0->counter - temp_v0->data[button].timestamp;
}

// Frames the button has been held (0 while it is up).
s32 inputHistory_framesHeld(InputHistory* arg0, ButtonId button) {
    ButtonData* temp_v0;

    temp_v0 = __get_button_data_ptr(arg0, arg0->latest[button]);
    if (!temp_v0->data[button].pressed) {
        return 0;
    }
    return arg0->counter - temp_v0->data[button].timestamp;
}

// Copies the analogue stick (x, y).
void inputHistory_getStick(InputHistory* arg0, f32* joystick_values_out) {
    f32* joystick_values;

    joystick_values = __get_stick_data_ptr(arg0);
    joystick_values_out[0] = joystick_values[0];
    joystick_values_out[1] = joystick_values[1];
}

// True only on the frame the button was let go.
int inputHistory_justReleased(InputHistory* arg0, ButtonId button) {
    ButtonData* temp_v0;

    temp_v0 = __get_button_data_ptr(arg0, arg0->latest[button]);
    return !temp_v0->data[button].pressed && (arg0->counter - temp_v0->data[button].timestamp) == 1;
}

// True only on the frame the button went down.
int inputHistory_justPressed(InputHistory* arg0, ButtonId button) {
    ButtonData* temp_v0;

    temp_v0 = __get_button_data_ptr(arg0, arg0->latest[button]);
    return temp_v0->data[button].pressed && (arg0->counter - temp_v0->data[button].timestamp) == 1;
}

// Frees the history.
void inputHistory_free(InputHistory* arg0) {
    heap_free(arg0);
}

// Lets the memory manager move the history; returns its new address.
InputHistory* inputHistory_defrag(InputHistory* arg0) {
    return (InputHistory*)defrag(arg0);
}

// Makes a new history keeping history_len changes per button.
InputHistory* inputHistory_new(s32 arg0) {
    InputHistory* ret = (InputHistory*)heap_alloc(sizeof(InputHistory) + sizeof(ButtonData) * arg0 + sizeof(f32) * 2);
    ret->counter = 0x64;
    ret->controller_index = 0xFF;
    ret->mode = 0;
    ret->history_len = arg0;
    inputHistory_clear(ret);
    return ret;
}

// Forgets all button changes and centres the stick.
void inputHistory_clear(InputHistory* arg0) {
    s32 i;
    s32 j;
    ButtonData* cur_data;

    for (i = 0; i < BUTTON_COUNT; i++) {
        arg0->latest[i] = 0;
        arg0->scripted_timer[i] = 0;        
    }

    // Clear every button data buffer.
    cur_data = GET_BUTTON_DATA(arg0);
    for (i = 0; i < arg0->history_len; i++) {
        for (j = 0; j < BUTTON_COUNT; j++) {
            cur_data->data[j].pressed = 0;
            cur_data->data[j].timestamp = 0;
        }
        cur_data++;
    }

    // The analog stick values are directly after the button data, so 
    // cur_data points to them after the previous loop. Use this to clear the stick values.
    ((f32*)cur_data)[0] = ((f32*)cur_data)[1] = 0.0f;
}

// Connects the history to a controller port and switches it to live input.
void inputHistory_setController(InputHistory* arg0, s32 arg1) {
    arg0->controller_index = arg1;
    inputHistory_setMode(arg0, INPUT_MODE_LIVE);
}

// Switches where presses come from (INPUT_MODE_*).
void inputHistory_setMode(InputHistory* arg0, s32 arg1) {
    s32 i;
    arg0->mode = arg1;
    if (arg1 == INPUT_MODE_SCRIPTED) {
        for (i = 0; i < BUTTON_COUNT; i++) {
            arg0->scripted_timer[i] = 0;
        }
    }
}

// Once per frame: reads the controller (live mode) or ticks the scripted timers, recording every button change. REMAP HOOK: the four controller_get* calls at the top decide which physical button becomes which ButtonId.
void inputHistory_update(InputHistory* arg0) {
    s32 i;
    s32 j;
    s32 sp8C;
    ButtonData* prev_data;
    s32 was_pressed;
    s32 is_pressed;
    s32 sp48[BUTTON_COUNT];

    if (arg0->mode == INPUT_MODE_LIVE) {
        sp8C = arg0->controller_index;
        sp48[BUTTON_START] = controller_getStartFrames(arg0->controller_index); //get start Button
        controller_getSideButtons(sp8C, &sp48[BUTTON_Z]); //pfsManager_copyShouldButtons
        controller_getDpad(sp8C, &sp48[BUTTON_D_UP]); //pfsManager_copyDPadButtons
        controller_getFaceButtons(sp8C, &sp48[BUTTON_A]); //pfsManager_copyFaceButtons
        for (i = 0; i < BUTTON_COUNT; i++) {
            prev_data = __get_button_data_ptr(arg0, arg0->latest[i]);
            is_pressed = sp48[i] ? 1 : 0;
            was_pressed = prev_data->data[i].pressed;
            if (is_pressed ^ was_pressed) {
                arg0->latest[i]++;
                arg0->latest[i] %= arg0->history_len;
                prev_data = __get_button_data_ptr(arg0, arg0->latest[i]);
                prev_data->data[i].timestamp = arg0->counter;
                prev_data->data[i].pressed = is_pressed;
            }
        }
        controller_getStick(sp8C, __get_stick_data_ptr(arg0));
    } else if (arg0->mode == INPUT_MODE_SCRIPTED) {
        for (j = 0; j < BUTTON_COUNT; j++) {
            if (arg0->scripted_timer[j] != 0) {
                s32 temp_s3 = __get_button_data_ptr(arg0, arg0->latest[j])->data[j].pressed;
                arg0->scripted_timer[j]--;
                if (!arg0->scripted_timer[j]) {
                    arg0->latest[j] = arg0->latest[j] + 1;
                    arg0->latest[j] %= arg0->history_len;
                    prev_data = __get_button_data_ptr(arg0, arg0->latest[j]);
                    prev_data->data[j].timestamp = arg0->counter;
                    prev_data->data[j].pressed = temp_s3 ^ 1;
                }
            }
        }
    }
    arg0->counter++;
}
