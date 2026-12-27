#ifndef __BA_KEY_H__
#define __BA_KEY_H__

#include <ultra64.h>

#include "buttons.h"     // ButtonId
#include "ba/playerstate.h" // PlayerState
#include "core2/1E965B0.h"  // InputHistory


// The player's buttons: their input history plus "locks" that make the game ignore a
// button (e.g. during cutscenes or certain moves). bakey_pressed() etc. return 0 for locked buttons.
typedef struct ba_key_s {
    InputHistory *history; // this player's button history (see core2/1E965B0.h)
    s32 locked_mask;      // one bit per ButtonId that is currently locked
    u8 lock_next_update;  // lock every button on the next update (set at init)
    u8 lock_all;          // while set, every button is locked
    u8 lock[0xE];         // per button: 0 = free, 1 = locked, 2 = locked for one frame
    u8 locked[0xE];       // per button: the lock that applies this frame (1/2 = button reads as not pressed)
} BaKey;

// Definitions
s32 bakey_getStructSize(void);
s32 bakey_getControllerIndex(PlayerState *self);
void bakey_wasDownChangesAgo(PlayerState *self, ButtonId id, s32 arg2);
s32 bakey_getStateLengthChangesAgo(PlayerState* self, ButtonId id, s32 arg2); 
s32 bakey_isAllLocked(PlayerState *self);
s32 bakey_heldCount(PlayerState *self, ButtonId id);
s32 bakey_releaseCount(PlayerState *self, ButtonId id);
void bakey_getStick(PlayerState *self, f32 pStickValues[2]);
int bakey_held(PlayerState *self, ButtonId id);
int bakey_released(PlayerState *self, ButtonId id);
int bakey_pressed(PlayerState *self, ButtonId id);
int bakey_newlyReleased(PlayerState *self, ButtonId id);
void bakey_free(PlayerState *self);
void bakey_defrag(PlayerState *self);
void bakey_init(PlayerState *self);
void bakey_setControllerIndex(PlayerState *self, s32 controller_index);
void bakey_setAllLocks(PlayerState *self, s32 value);
void bakey_setLockAll(PlayerState *self, s32 arg1);
s32 bakey_setState(PlayerState *self, ButtonId id, int arg2);
int bakey_areAllButtonsLocked(PlayerState *self);
void bakey_update(PlayerState *self);


#endif // __BA_KEY_H__
