#include "gc/audiolist.h"

extern s32 D_808000F0_gcaudiolist[];
void gcaudiolist_play(s32 arg0) {
    func_800C4AF0(0, D_808000F0_gcaudiolist[arg0], arg0);
}


void gcaudiolist_playAtVolume(s32 arg0, s32 arg1) {
    sfxsource_setSoundListVolume(arg1);
    func_800C4AF0(0, D_808000F0_gcaudiolist[arg0]);
}
