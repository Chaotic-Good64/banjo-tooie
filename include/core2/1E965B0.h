#ifndef __CORE2_1E965B0_H__
#define __CORE2_1E965B0_H__

#include <ultra64.h>

#include "buttons.h"

// One player's button history. Instead of just "is A down", it remembers *when* each
// button last changed (a small ring buffer per button), so the game can ask
// "pressed this exact frame?", "held for how long?", "released how long ago?".
// The game-level button list (ButtonId: Start, Z, L, R, D-pad, A, B, C-buttons) is filled
// from the controller in inputHistory_update: the cleanest place to remap buttons.
typedef struct {
    u32 counter;            // frame counter, +1 every update
    u8 history_len;         // how many change records each button keeps
    u8 mode;                // INPUT_MODE_*: where button presses come from
    u8 controller_index;    // which controller port feeds this history (0xFF = none)
    u8 pad7;
    u8 latest[BUTTON_COUNT];          // per button: which history record is the newest
    u8 scripted_timer[BUTTON_COUNT];  // INPUT_MODE_SCRIPTED: frames until this button flips
    // followed in memory by: ButtonData[history_len], then the stick (f32 x, y)
} InputHistory;

#define INPUT_MODE_OFF      0
#define INPUT_MODE_SCRIPTED 1 // presses come from scripted_timer countdowns (no controller)
#define INPUT_MODE_LIVE     2 // presses come from the real controller

u8 inputHistory_getControllerIndex(InputHistory* arg0);
s32 inputHistory_wasDownChangesAgo(InputHistory* arg0, ButtonId button, s32 arg2);
u32 inputHistory_getStateLengthChangesAgo(InputHistory* arg0, ButtonId button, s32 arg2);
s32 inputHistory_isDown(InputHistory* arg0, ButtonId button);
s32 inputHistory_framesSinceReleased(InputHistory* arg0, ButtonId button);
s32 inputHistory_framesHeld(InputHistory* arg0, ButtonId button);
void inputHistory_getStick(InputHistory* arg0, f32* joystick_values_out);
int inputHistory_justReleased(InputHistory* arg0, ButtonId button);
int inputHistory_justPressed(InputHistory* arg0, ButtonId button);
void inputHistory_free(InputHistory* arg0);
InputHistory* inputHistory_defrag(InputHistory* arg0);
InputHistory* inputHistory_new(s32 arg0);
void inputHistory_clear(InputHistory* arg0);
void inputHistory_setController(InputHistory* arg0, s32 arg1);
void inputHistory_setMode(InputHistory* arg0, s32 arg1);
void inputHistory_update(InputHistory* arg0);

#endif // __CORE2_1E965B0_H__
