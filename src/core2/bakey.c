#include "common.h"

#include "ba/key.h"

#define AS_BOOL(x) ((x) != 0)


// Size of the player's button data.
s32 bakey_getStructSize(void) {
    return sizeof(BaKey);
}

// Which controller port this player reads.
s32 bakey_getControllerIndex(PlayerState *self) {
    return inputHistory_getControllerIndex(self->key->history);
}

// Was the button down, a number of changes back in its history?
void bakey_wasDownChangesAgo(PlayerState *self, ButtonId id, s32 arg2) {
    inputHistory_wasDownChangesAgo(self->key->history, id, arg2);
}

// How long a past (or current) up/down state of the button lasted, in frames.
s32 bakey_getStateLengthChangesAgo(PlayerState* self, ButtonId id, s32 arg2) {
	return inputHistory_getStateLengthChangesAgo(self->key->history, id, arg2);
}

// Is the "lock every button" switch on?
s32 bakey_isAllLocked(PlayerState *self){
    return self->key->lock_all;
}

// Frames the button has been held (0 if up or locked).
s32 bakey_heldCount(PlayerState *self, ButtonId id) {
    if(self->key->locked[id]) {
        return 0;
    }
    return inputHistory_framesHeld(self->key->history, id);
}

// Frames since the button was let go.
s32 bakey_releaseCount(PlayerState *self, ButtonId id) {
    return inputHistory_framesSinceReleased(self->key->history, id);
}

// Copies the analogue stick (x, y).
void bakey_getStick(PlayerState *self, f32 pStickValues[2]) {
    inputHistory_getStick(self->key->history, pStickValues);
}

// Is the button down right now? (always no while locked)
int bakey_held(PlayerState *self, ButtonId id) {
    if (self->key->locked[id]) {
        return 0;
    }
    return inputHistory_isDown(self->key->history, id);
}

// Is the button up right now?
int bakey_released(PlayerState *self, ButtonId id) {
    return !inputHistory_isDown(self->key->history, id);
}

// Did the button go down this exact frame? (always no while locked) Most moves check this.
int bakey_pressed(PlayerState *self, ButtonId id) {
    if (self->key->locked[id]) {
        return 0;
    }
    return inputHistory_justPressed(self->key->history, id);
}

// Did the button come up this exact frame?
int bakey_newlyReleased(PlayerState *self, ButtonId id) {
    return inputHistory_justReleased(self->key->history, id);
}

// Frees the player's button history.
void bakey_free(PlayerState *self) {
    inputHistory_free(self->key->history);
}

// Lets the memory manager move the history.
void bakey_defrag(PlayerState *self) {
    self->key->history = inputHistory_defrag(self->key->history);
}

// Sets up the player's buttons: new history, everything unlocked, all locked for the first frame.
void bakey_init(PlayerState *self) {
    ButtonId id;
    self->key->history = inputHistory_new(2);
    self->key->lock_all = 0;
    self->key->locked_mask = 0;
    self->key->lock_next_update = 1;
    for (id = 0; id < BUTTON_COUNT; id++) {
        self->key->lock[id] = 0;
        self->key->locked[id] = 0;
    }
}

// Connects this player to a controller port.
void bakey_setControllerIndex(PlayerState *self, s32 arg1) {
    inputHistory_setController(self->key->history, arg1);
}

// Sets the same lock value (0/1/2) on every button.
void bakey_setAllLocks(PlayerState *self, s32 value) {
    int i;
    for (i = 0; i < BUTTON_COUNT; i++) {
        bakey_setState(self, i, value);
    } 
}

// Turns the "lock every button" switch on or off.
void bakey_setLockAll(PlayerState *self, s32 arg1) {
    self->key->lock_all = arg1;
}

// Sets one button's lock (0 free, 1 locked, 2 one frame). Returns the lock that was in effect.
s32 bakey_setState(PlayerState *self, ButtonId id, int arg2) {
    int value = self->key->lock[id];
    if (AS_BOOL(value == 1) && AS_BOOL(arg2 == 2)) {
        return self->key->locked[id];
    }

    if (arg2 != 0) {
        self->key->locked_mask |= (1 << id);
    } else {
        self->key->locked_mask &= ~(1 << id);
    }
    self->key->lock[id] = arg2;
    return self->key->locked[id];
}

// True if all 14 buttons are locked.
int bakey_areAllButtonsLocked(PlayerState *self) {
    return (self->key->locked_mask ^ 0x3FFF) == 0;
}

// Once per frame: updates the history, applies the locks, and clears one-frame locks.
void bakey_update(PlayerState *self) {
    ButtonId id;
    inputHistory_update(self->key->history);
    if (!bs_hasControlFlags(self, 0x40) || self->key->lock_all || self->key->lock_next_update) {
        self->key->lock_next_update = 0;
        for(id = 0; id < BUTTON_COUNT; id++){
            bakey_setState(self, id, 2);
        }
    }
    for(id = 0; id < BUTTON_COUNT; id++){
        self->key->locked[id] = self->key->lock[id];
        if(self->key->lock[id]) {
            if (self->key->lock[id] == 2) {
                bakey_setState(self, id, 0);
            }
        }
    }
}
