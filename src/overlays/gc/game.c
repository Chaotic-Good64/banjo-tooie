#include "gc/game.h"

void gcgame_reset(s32 arg0) 
{
    controller_clearState();
    rand_setInitSeed();
    func_800EBB5C();
    main_resetFrameCount();
    func_800DA0B4();
    func_800DA0D8();
    bs_multiCharSetup();
    bs_resetStoredState();
    hud_initItems();
    inventory_setup();
    itemscore_timeScores_clear();
    _gccollectDll_resetFlags();
    taxi_initRoutes();
    multiChar_resetScores();
    meter_resetSavedAir();
    ability_resetCooldowns();
    if (arg0 != 0) {
        //Load Save Data
        game_applyPendingLoad();
        _gcgamefix_apply();
    }
    player_resetHealthState();
    cheat_applyAmmoCapacities(0);
    func_800D162C();
}

void clearScoreStates(void)
{
    comusic_stopTracks();
    func_800CB610();
    _gccollectDll_entrypoint_3();
    inventory_free();
    //Do Nothing
    func_8009E8B4();
    character_freeStoredCharacters();
    scoreState_freeAll();
}
