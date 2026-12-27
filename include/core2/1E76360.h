#ifndef __CORE2_1E76360_H__
#define __CORE2_1E76360_H__

#include <ultra64.h>

#include "common.h"
#include "ba/playerstate.h"
#include "bs/state.h"
#include "bs.h"
/*
#include "bs/stand.h"
#include "bs/walk.h"
#include "bs/jump.h"
#include "bs/crouch.h"
#include "bs/claw.h"
#include "bs/mum.h"
#include "bs/rest.h"
#include "bs/ledge.h"
#include "bs/begghead.h"
#include "bs/beggass.h"
#include "bs/snowball.h"
#include "bs/ban/shack.h"
#include "bs/ban/sack.h"
#include "bs/ban/snooze.h"
#include "bs/bbuster.h"
#include "bs/bpeck.h"
#include "bs/bflap.h"
#include "bs/bflip.h"
#include "bs/bbarge.h"
#include "bs/btrot.h"
#include "bs/bfly.h"
#include "bs/bwhirl.h"
#include "bs/hock.h"
#include "bs/blongleg.h"
#include "bs/twirl.h"
#include "bs/washer.h"
#include "bs/jig.h"
#include "bs/carry.h"
#include "bs/die.h"
#include "bs/silowait.h"
#include "bs/sub.h"
#include "bs/kaz/stilt.h"
#include "bs/climb.h"
#include "bs/timeout.h"
#include "bs/rebound.h"
#include "bs/kaz/paddle.h"
#include "bs/kaz/eggass.h"
#include "bs/kaz/egghead.h"
#include "bs/splitup.h"
#include "bs/statue.h"
#include "bs/splat.h"
#include "bs/swim.h"
#include "bs/beemain.h"
#include "bs/kaz/still.h"
#include "bs/babykaz.h"
#include "bs/firstp.h"
#include "bs/stonehead.h"
#include "bs/mum/swim.h"
#include "bs/mum/attack.h"
#include "bs/mum/splat.h"
#include "bs/kaz/ow.h"
#include "bs/kaz/die.h"
#include "bs/crashout.h"
#include "bs/chokedie.h"
#include "bs/ride.h"
#include "bs/trexsmall.h"
#include "bs/trexlarge.h"
#include "bs/kaz/torpedo.h"
#include "bs/kaz/fly.h"
#include "bs/kaz/shoesspringjump.h"
#include "bs/kaz/shoessuckspline.h"
#include "bs/breegullbash.h"
#include "bs/bkflamethrower.h"
*/
extern BsScript _bsstand_state1_getScript(BsScriptType);
extern BsScript _bswalk_state2_getScript(BsScriptType);
extern BsScript _bswalk_walk_getScript(BsScriptType);
extern BsScript _bswalk_run_getScript(BsScriptType);
extern BsScript _bsjump_jump_getScript(BsScriptType);
extern BsScript _bsclaw_getScript(BsScriptType);
extern BsScript _bscrouch_getScript(BsScriptType);
extern BsScript _bsbtrot_ttrotJump_getScript(BsScriptType);
extern BsScript _bsbegghead_getScript(BsScriptType);
extern BsScript _bsbeggass_getScript(BsScriptType);
extern BsScript _bsturn_getScript(BsScriptType);
extern BsScript _bstimeout_stateD_getScript(BsScriptType);
extern BsScript _bsow_getScript(BsScriptType);
extern BsScript _bsbbuster_getScript(BsScriptType);
extern BsScript _bsbflap_getScript(BsScriptType);
extern BsScript _bsbpeck_getScript(BsScriptType);
extern BsScript _bsbflip_getScript(BsScriptType);
extern BsScript _bsbbarge_getScript(BsScriptType);
extern BsScript _bsbtrot_ttrotEnter_getScript(BsScriptType);
extern BsScript _bsbtrot_state15_getScript(BsScriptType);
extern BsScript _bsbtrot_ttrotWalk_getScript(BsScriptType);
extern BsScript _bsbtrot_ttrotExit_getScript(BsScriptType);
extern BsScript _bsbfly_state18_getScript(BsScriptType);
extern BsScript _bsbswim_swimUnderwaterKickPush_getScript(BsScriptType);
extern BsScript _bsbwhirl_wonderwingStart_getScript(BsScriptType);
extern BsScript _bsbwhirl_wonderwingIdle_getScript(BsScriptType);
extern BsScript _bsbwhirl_wonderwingWalk_getScript(BsScriptType);
extern BsScript _bsbwhirl_wonderwingJump_getScript(BsScriptType);
extern BsScript _bsbwhirl_wonderwingExit_getScript(BsScriptType);
extern BsScript _bswalk_tiptoe_getScript(BsScriptType);
extern BsScript _bsstand_landing_getScript(BsScriptType);
extern BsScript _bsbshock_shockSpringReady_getScript(BsScriptType);
extern BsScript _bsbshock_shockSpringJump_getScript(BsScriptType);
extern BsScript _bsbfly_flightLaunch_getScript(BsScriptType);
extern BsScript _bsbfly_flying_getScript(BsScriptType);
extern BsScript _bsblongleg_wadingBootsStart_getScript(BsScriptType);
extern BsScript _bsblongleg_state26_getScript(BsScriptType);
extern BsScript _bsblongleg_state27_getScript(BsScriptType);
extern BsScript _bsblongleg_state28_getScript(BsScriptType);
extern BsScript _bsblongleg_state29_getScript(BsScriptType);
extern BsScript _bsbfly_state2A_getScript(BsScriptType);
extern BsScript _bsbswim_swimUnderwaterKick_getScript(BsScriptType);
extern BsScript _bsbswim_swimUnderwaterKazPush_getScript(BsScriptType);
extern BsScript _bsswim_swimIdle_getScript(BsScriptType);
extern BsScript _bsswim_swimPaddle_getScript(BsScriptType);
extern BsScript _bsjump_entrypoint_7(BsScriptType);
extern BsScript _bsbswim_dive_getScript(BsScriptType);
extern BsScript _bstwirl_getScript(BsScriptType);
extern BsScript _bswasher_state32_getScript(BsScriptType);
extern BsScript _bswasher_state33_getScript(BsScriptType);
extern BsScript _bsjig_state34_getScript(BsScriptType);
extern BsScript _bswasher_state35_getScript(BsScriptType);
extern BsScript _bswasher_state36_getScript(BsScriptType);
extern BsScript _bswasher_state37_getScript(BsScriptType);
extern BsScript _bswasher_state38_getScript(BsScriptType);
extern BsScript _bsbswim_state39_getScript(BsScriptType);
extern BsScript _bscarry_state3A_getScript(BsScriptType);
extern BsScript _bscarry_state3B_getScript(BsScriptType);
extern BsScript _bstalk_entrypoint_3(BsScriptType);
extern BsScript _bsjump_fallTumbling_getScript(BsScriptType);
extern BsScript _bswasher_state3E_getScript(BsScriptType);
extern BsScript _bsjump_state3F_getScript(BsScriptType);
extern BsScript _bscarry_state40_getScript(BsScriptType);
extern BsScript _bsdie_fallDeath_getScript(BsScriptType);
extern BsScript _bssilowait_entrypoint_0(BsScriptType);
extern BsScript _bswasher_state43_getScript(BsScriptType);
extern BsScript _bsjig_state44_getScript(BsScriptType);
extern BsScript _bsbtrot_state45_getScript(BsScriptType);
extern BsScript _bssub_state46_getScript(BsScriptType);
extern BsScript _bskazstilt_kazWadingBootsStart_getScript(BsScriptType);
extern BsScript _bskazstilt_state48_getScript(BsScriptType);
extern BsScript _bskazstilt_state49_getScript(BsScriptType);
extern BsScript _bskazstilt_state4A_getScript(BsScriptType);
extern BsScript _bskazstilt_state4B_getScript(BsScriptType);
extern BsScript _bsbswim_state4C_getScript(BsScriptType);
extern BsScript _bskazstilt_state4D_getScript(BsScriptType);
extern BsScript _bskazstilt_state4E_getScript(BsScriptType);
extern BsScript _bsclimb_state4F_getScript(BsScriptType);
extern BsScript _bsclimb_state50_getScript(BsScriptType);
extern BsScript _bsjump_state51_getScript(BsScriptType);
extern BsScript _bstimeout_state53_getScript(BsScriptType);
extern BsScript _bsbswim_state54_getScript(BsScriptType);
extern BsScript _bsblongleg_state55_getScript(BsScriptType);
extern BsScript _bsrebound_getScript(BsScriptType);
extern BsScript _bsbfly_state57_getScript(BsScriptType);
extern BsScript _bsbfly_state58_getScript(BsScriptType);
extern BsScript _bsbfly_state59_getScript(BsScriptType);
extern BsScript _bsthrow_getScript(BsScriptType);
extern BsScript _bskazstilt_state5C_getScript(BsScriptType);
extern BsScript _bswasher_state5D_getScript(BsScriptType);
extern BsScript _bsbanshack_state5E_getScript(BsScriptType);
extern BsScript _bsbanshack_state5F_getScript(BsScriptType);
extern BsScript _bsbansnooze_state60_getScript(BsScriptType);
extern BsScript _bsbansnooze_state61_getScript(BsScriptType);
extern BsScript _bsblongleg_state62_getScript(BsScriptType);
extern BsScript _bstntswim_state63_getScript(BsScriptType);
extern BsScript _bstntswim_state64_getScript(BsScriptType);
extern BsScript _bskazpaddle_state65_getScript(BsScriptType);
extern BsScript _bskazpaddle_state66_getScript(BsScriptType);
extern BsScript _bskazegghead_getScript(BsScriptType);
extern BsScript _bskazeggass_getScript(BsScriptType);
extern BsScript _bssplitup_state69_getScript(BsScriptType);
extern BsScript _bssplitup_state6A_getScript(BsScriptType);
extern BsScript _bsbeemain_state6B_getScript(BsScriptType);
extern BsScript _bsbanbflip_getScript(BsScriptType);
extern BsScript _bsbanswim_state6D_getScript(BsScriptType);
extern BsScript _bsbansack_state6E_getScript(BsScriptType);
extern BsScript _bstaxi_state6F_getScript(BsScriptType);
extern BsScript _bsstatue_state70_getScript(BsScriptType);
extern BsScript _bsbtrot_state71_getScript(BsScriptType);
extern BsScript _bssplat_getScript(BsScriptType);
extern BsScript _bsrest_state73_getScript(BsScriptType);
extern BsScript _bsrest_state74_getScript(BsScriptType);
extern BsScript _bsrest_state75_getScript(BsScriptType);
extern BsScript _bsbfly_state76_getScript(BsScriptType);
extern BsScript _bsswim_state77_getScript(BsScriptType);
extern BsScript _bsbswim_getWaterFallState(BsScriptType);
extern BsScript _bsbtrot_state79_getScript(BsScriptType);
extern BsScript _bswalk_wadingWalk_getScript(BsScriptType);
extern BsScript _bsbtrot_state7B_getScript(BsScriptType);
extern BsScript _bsride_state7C_getScript(BsScriptType);
extern BsScript _bsbansack_state7D_getScript(BsScriptType);
extern BsScript _bsbansack_state7E_getScript(BsScriptType);
extern BsScript _bsbswim_state7F_getScript(BsScriptType);
extern BsScript _bsbansack_state80_getScript(BsScriptType);
extern BsScript _bsbanswim_state81_getScript(BsScriptType);
extern BsScript _bsbanswim_state82_getScript(BsScriptType);
extern BsScript _bssub_state83_getScript(BsScriptType);
extern BsScript _bsbswim_entrypoint_14(BsScriptType);
extern BsScript _bsbeemain_state85_getScript(BsScriptType);
extern BsScript _bsbeemain_state86_getScript(BsScriptType);
extern BsScript _bsbeemain_state87_getScript(BsScriptType);
extern BsScript _bsbeemain_state88_getScript(BsScriptType);
extern BsScript _bsbeemain_state89_getScript(BsScriptType);
extern BsScript _bsbeemain_state8A_getScript(BsScriptType);
extern BsScript _bsbeefly_state8B_getScript(BsScriptType);
extern BsScript _bsbeefly_state8C_getScript(BsScriptType);
extern BsScript _bsbeefly_state8D_getScript(BsScriptType);
extern BsScript _bswasher_state8E_getScript(BsScriptType);
extern BsScript _bskazstill_entrypoint_10(BsScriptType);
extern BsScript _bsbanswim_state90_getScript(BsScriptType);
extern BsScript _bsbfly_state91_getScript(BsScriptType);
extern BsScript _bswasher_state92_getScript(BsScriptType);
extern BsScript _bskazstill_state93_getScript(BsScriptType);
extern BsScript _bsbabykaz_state94_getScript(BsScriptType);
extern BsScript _bsbtrot_state95_getScript(BsScriptType);
extern BsScript _bsswim_entrypoint_3(BsScriptType);
extern BsScript _bsbswim_state97_getScript(BsScriptType);
extern BsScript _bsstand_entrypoint_12(BsScriptType);
extern BsScript _bsbfly_entrypoint_9(BsScriptType);
extern BsScript _bsbtrot_state9A_getScript(BsScriptType);
extern BsScript _bsblongleg_state9B_getScript(BsScriptType);
extern BsScript _bsbtrot_state9C_getScript(BsScriptType);
extern BsScript _bsbeemain_state9D_getScript(BsScriptType);
extern BsScript _bsclimb_state9E_getScript(BsScriptType);
extern BsScript _bscarry_state9F_getScript(BsScriptType);
extern BsScript _bscarry_stateA0_getScript(BsScriptType);
extern BsScript _bsfirstp_stateA1_getScript(BsScriptType);
extern BsScript _bsbswim_stateA2_getScript(BsScriptType);
extern BsScript _bsbeemain_stateA3_getScript(BsScriptType);
extern BsScript _bsbwhirl_stateA4_getScript(BsScriptType);
extern BsScript _bsbwhirl_entrypoint_27(BsScriptType);
extern BsScript _bsledge_gripGrabIdle_getScript(BsScriptType);
extern BsScript _bsledge_gripGrabMove_getScript(BsScriptType);
extern BsScript _bsledge_gripGrabStart_getScript(BsScriptType);
extern BsScript _bsledge_gripGrabAttack_getScript(BsScriptType);
extern BsScript _bsledge_gripGrabClimb_getScript(BsScriptType);
extern BsScript _bsstonehead_stateAB_getScript(BsScriptType);
extern BsScript _bsstonehead_stateAC_getScript(BsScriptType);
extern BsScript _bsstonehead_stateAD_getScript(BsScriptType);
extern BsScript _bsstonehead_stonyJump_getScript(BsScriptType);
extern BsScript _bsstonehead_stateAF_getScript(BsScriptType);
extern BsScript _bsstonehead_stateB0_getScript(BsScriptType);
extern BsScript _bsstonehead_stateB1_getScript(BsScriptType);
extern BsScript _bsstonehead_stonyWalk_getScript(BsScriptType);
extern BsScript _bsstonehead_stonyIdle_getScript(BsScriptType);
extern BsScript _bsstonehead_stonyAttack_getScript(BsScriptType);
extern BsScript _bsstonehead_stateB5_getScript(BsScriptType);
extern BsScript _bsbbilldrill_entrypoint_3(BsScriptType);
extern BsScript _bsride_stateB7_getScript(BsScriptType);
extern BsScript _bssplitup_entrypoint_11(BsScriptType);
extern BsScript _bssplitup_stateB9_getScript(BsScriptType);
extern BsScript _bssplitup_stateBA_getScript(BsScriptType);
extern BsScript _bskazstill_stateBB_getScript(BsScriptType);
extern BsScript _bskazmove_stateBC_getScript(BsScriptType);
extern BsScript _bskazjump_stateBD_getScript(BsScriptType);
extern BsScript _bskazglide_stateBE_getScript(BsScriptType);
extern BsScript _bsbswim_stateBF_getScript(BsScriptType);
extern BsScript _bsbeefly_stateC0_getScript(BsScriptType);
extern BsScript _bskazshock_entrypoint_8(BsScriptType);
extern BsScript _bskazwingwhack_entrypoint_1(BsScriptType);
extern BsScript _bskazshock_stateC3_getScript(BsScriptType);
extern BsScript _bskazwingwhack_stateC4_getScript(BsScriptType);
extern BsScript _bskazhatch_getScript(BsScriptType);
extern BsScript _bskazspring_getScript(BsScriptType);
extern BsScript _bskazmove_stateC7_getScript(BsScriptType);
extern BsScript _bsfirstp_fpEnterSlow_getScript(BsScriptType);
extern BsScript _bsfirstp_stateC9_getScript(BsScriptType);
extern BsScript _bsfirstp_fpIdle_getScript(BsScriptType);
extern BsScript _bsfirstp_fpEnterFast_getScript(BsScriptType);
extern BsScript _bsfirstp_putAwayKazFast_getScript(BsScriptType);
extern BsScript _bsfirstp_stateCD_getScript(BsScriptType);
extern BsScript _bsfirstp_3pKazGunWalk_getScript(BsScriptType);
extern BsScript _bsfirstp_stateCF_getScript(BsScriptType);
extern BsScript _bsfirstp_stateD0_getScript(BsScriptType);
extern BsScript _bsfirstp_fpWalk_getScript(BsScriptType);
extern BsScript _bsfirstp_beakBayonet_getScript(BsScriptType);
extern BsScript _bsfirstp_fpHeavyEggFire_getScript(BsScriptType);
extern BsScript _bsfirstp_stateD7_getScript(BsScriptType);
extern BsScript _bsfirstp_fpEggFire_getScript(BsScriptType);
extern BsScript _bsfirstp_fpFrozen_getScript(BsScriptType);
extern BsScript _bsfirstp_fpHurt_getScript(BsScriptType);
extern BsScript _bsfirstp_fpSmallDie_getScript(BsScriptType);
extern BsScript _bsfirstp_fpExplodeDie_getScript(BsScriptType);
extern BsScript _bskazcrouch_getScript(BsScriptType);
extern BsScript _bskazstill_stateDE_getScript(BsScriptType);
extern BsScript _bskazjump_stateDF_getScript(BsScriptType);
extern BsScript _bskazjump_stateE0_getScript(BsScriptType);
extern BsScript _bskazjump_stateE1_getScript(BsScriptType);
extern BsScript _bsbanpackwhack_getScript(BsScriptType);
extern BsScript _bsmumstill_entrypoint_1(BsScriptType);
extern BsScript _bsmummove_stateE6_getScript(BsScriptType);
extern BsScript _bsmummove_stateE7_getScript(BsScriptType);
extern BsScript _bsmum_stateE8_getScript(BsScriptType);
extern BsScript _bsmum_stateE9_getScript(BsScriptType);
extern BsScript _bsmum_stateEA_getScript(BsScriptType);
extern BsScript _bsmum_stateEB_getScript(BsScriptType);
extern BsScript _bsmum_stateEC_getScript(BsScriptType);
extern BsScript _bsbswim_stateED_getScript(BsScriptType);
extern BsScript _bsmum_stateEE_getScript(BsScriptType);
extern BsScript _bsmumstill_stateEF_getScript(BsScriptType);
extern BsScript _bsmumswim_stateF0_getScript(BsScriptType);
extern BsScript _bsmumswim_stateF1_getScript(BsScriptType);
extern BsScript _bsmumswim_stateF2_getScript(BsScriptType);
extern BsScript _bsmumswim_stateF3_getScript(BsScriptType);
extern BsScript _bsmumswim_stateF4_getScript(BsScriptType);
extern BsScript _bsmum_stateF5_getScript(BsScriptType);
extern BsScript _bsmum_stateF6_getScript(BsScriptType);
extern BsScript _bsmumattack_getScript(BsScriptType);
extern BsScript _bsstatue_stateF8_getScript(BsScriptType);
extern BsScript _bsstatue_stateF9_getScript(BsScriptType);
extern BsScript _bsstatue_stateFA_getScript(BsScriptType);
extern BsScript _bsstatue_stateFB_getScript(BsScriptType);
extern BsScript _bsstatue_stateFC_getScript(BsScriptType);
extern BsScript _bsstatue_stateFD_getScript(BsScriptType);
extern BsScript _bsstatue_stateFE_getScript(BsScriptType);
extern BsScript _bsmumsplat_getScript(BsScriptType);
extern BsScript _bskazow_state100_getScript(BsScriptType);
extern BsScript _bskazdie_getScript(BsScriptType);
extern BsScript _bsdie_state102_getScript(BsScriptType);
extern BsScript _bsdie_state103_getScript(BsScriptType);
extern BsScript _bstnt_state104_getScript(BsScriptType);
extern BsScript _bstnt_state105_getScript(BsScriptType);
extern BsScript _bstnt_state106_getScript(BsScriptType);
extern BsScript _bstnt_state107_getScript(BsScriptType);
extern BsScript _bstnt_state108_getScript(BsScriptType);
extern BsScript _bstnt_state109_getScript(BsScriptType);
extern BsScript _bstnt_state10A_getScript(BsScriptType);
extern BsScript _bstnt_state10B_getScript(BsScriptType);
extern BsScript _bstnt_state10C_getScript(BsScriptType);
extern BsScript _bstnt_state10D_getScript(BsScriptType);
extern BsScript _bstnt_state10E_getScript(BsScriptType);
extern BsScript _bstntswim_state10F_getScript(BsScriptType);
extern BsScript _bstntswim_state110_getScript(BsScriptType);
extern BsScript _bstntswim_state111_getScript(BsScriptType);
extern BsScript _bsvan_state112_getScript(BsScriptType);
extern BsScript _bsvan_state113_getScript(BsScriptType);
extern BsScript _bsvan_state114_getScript(BsScriptType);
extern BsScript _bsvan_state115_getScript(BsScriptType);
extern BsScript _bsvan_state116_getScript(BsScriptType);
extern BsScript _bsvan_state117_getScript(BsScriptType);
extern BsScript _bsvan_state118_getScript(BsScriptType);
extern BsScript _bsvan_state119_getScript(BsScriptType);
extern BsScript _bsvan_state11A_getScript(BsScriptType);
extern BsScript _bsvanswim_state11B_getScript(BsScriptType);
extern BsScript _bsvanswim_state11C_getScript(BsScriptType);
extern BsScript _bsvanswim_state11D_getScript(BsScriptType);
extern BsScript _bsmumcast_getScript(BsScriptType);
extern BsScript _bscrashout_getScript(BsScriptType);
extern BsScript _bschokedie_getScript(BsScriptType);
extern BsScript _bsvan_state121_getScript(BsScriptType);
extern BsScript _bstaxi_state122_getScript(BsScriptType);
extern BsScript _bstaxi_state123_getScript(BsScriptType);
extern BsScript _bstaxi_state124_getScript(BsScriptType);
extern BsScript _bstaxi_entrypoint_35(BsScriptType);
extern BsScript _bstaxi_state126_getScript(BsScriptType);
extern BsScript _bstaxi_state127_getScript(BsScriptType);
extern BsScript _bstaxi_state128_getScript(BsScriptType);
extern BsScript _bstaxi_state129_getScript(BsScriptType);
extern BsScript _bsride_state12A_getScript(BsScriptType);
extern BsScript _bsride_state12B_getScript(BsScriptType);
extern BsScript _bssub_state12C_getScript(BsScriptType);
extern BsScript _bssub_state12D_getScript(BsScriptType);
extern BsScript _bssub_state12E_getScript(BsScriptType);
extern BsScript _bssub_state12F_getScript(BsScriptType);
extern BsScript _bssub_state130_getScript(BsScriptType);
extern BsScript _bssub_state131_getScript(BsScriptType);
extern BsScript _bsbabykaz_state132_getScript(BsScriptType);
extern BsScript _bsbabykaz_state133_getScript(BsScriptType);
extern BsScript _bsbabykaz_state134_getScript(BsScriptType);
extern BsScript _bsbabykaz_state135_getScript(BsScriptType);
extern BsScript _bsbabykaz_state136_getScript(BsScriptType);
extern BsScript _bsbabykaz_state137_getScript(BsScriptType);
extern BsScript _bsbabykaz_state138_getScript(BsScriptType);
extern BsScript _bsfirstp_state139_getScript(BsScriptType);
extern BsScript _bskazow_state13A_getScript(BsScriptType);
extern BsScript _bstrexsmall_state13B_getScript(BsScriptType);
extern BsScript _bstrexsmall_state13C_getScript(BsScriptType);
extern BsScript _bstrexsmall_state13D_getScript(BsScriptType);
extern BsScript _bstrexsmall_state13E_getScript(BsScriptType);
extern BsScript _bstrexsmall_state13F_getScript(BsScriptType);
extern BsScript _bstrexsmall_state140_getScript(BsScriptType);
extern BsScript _bstrexsmall_state141_getScript(BsScriptType);
extern BsScript _bstrexsmall_state142_getScript(BsScriptType);
extern BsScript _bstrexsmall_state143_getScript(BsScriptType);
extern BsScript _bstrexsmall_state144_getScript(BsScriptType);
extern BsScript _bstrexsmall_state145_getScript(BsScriptType);
extern BsScript _bstrexsmall_entrypoint_15(BsScriptType);
extern BsScript _bstrexlarge_state147_getScript(BsScriptType);
extern BsScript _bstrexlarge_state148_getScript(BsScriptType);
extern BsScript _bstrexlarge_state149_getScript(BsScriptType);
extern BsScript _bstrexlarge_state14A_getScript(BsScriptType);
extern BsScript _bstrexlarge_state14B_getScript(BsScriptType);
extern BsScript _bstrexlarge_state14C_getScript(BsScriptType);
extern BsScript _bstrexlarge_state14D_getScript(BsScriptType);
extern BsScript _bstrexlarge_state14E_getScript(BsScriptType);
extern BsScript _bstrexlarge_state14F_getScript(BsScriptType);
extern BsScript _bstrexlarge_state150_getScript(BsScriptType);
extern BsScript _bstrexlarge_state151_getScript(BsScriptType);
extern BsScript _bstrexlarge_state152_getScript(BsScriptType);
extern BsScript _bskaztorpedo_state153_getScript(BsScriptType);
extern BsScript _bskaztorpedo_state154_getScript(BsScriptType);
extern BsScript _bskaztorpedo_state155_getScript(BsScriptType);
extern BsScript _bskaztorpedo_state156_getScript(BsScriptType);
extern BsScript _bsbswim_getInterruptState(BsScriptType);
extern BsScript _bskaztorpedo_state158_getScript(BsScriptType);
extern BsScript _bskaztorpedo_state159_getScript(BsScriptType);
extern BsScript _bskaztorpedo_state15A_getScript(BsScriptType);
extern BsScript _bskazglide_state15B_getScript(BsScriptType);
extern BsScript _bskazglide_state15C_getScript(BsScriptType);
extern BsScript _bskazpaddle_state15D_getScript(BsScriptType);
extern BsScript _bskazpaddle_state15E_getScript(BsScriptType);
extern BsScript _bskazpaddle_state15F_getScript(BsScriptType);
extern BsScript _bskazpaddle_state160_getScript(BsScriptType);
extern BsScript _bskazfly_state161_getScript(BsScriptType);
extern BsScript _bskazfly_state162_getScript(BsScriptType);
extern BsScript _bsbansack_sackEnter_getScript(BsScriptType);
extern BsScript _bsbansack_sackExit_getScript(BsScriptType);
extern BsScript _bsbansack_sackIdle_getScript(BsScriptType);
extern BsScript _bsbansack_sackWalk_getScript(BsScriptType);
extern BsScript _bsbansack_sackFloat_getScript(BsScriptType);
extern BsScript _bskaztorpedo_state168_getScript(BsScriptType);
extern BsScript _bsbansack_sackJump_getScript(BsScriptType);
extern BsScript _bsbanshack_shackPackEnter_getScript(BsScriptType);
extern BsScript _bsbanshack_shackPackExit_getScript(BsScriptType);
extern BsScript _bsbanshack_shackPackIdle_getScript(BsScriptType);
extern BsScript _bsbanshack_shackPackWalk_getScript(BsScriptType);
extern BsScript _bsbanshack_shackPackJump_getScript(BsScriptType);
extern BsScript _bsbansnooze_entrypoint_5(BsScriptType);
extern BsScript _bsbansnooze_snoozeIdle2_getScript(BsScriptType);
extern BsScript _bsbansnooze_snoozeEnter_getScript(BsScriptType);
extern BsScript _bsbansnooze_snoozeExit_getScript(BsScriptType);
extern BsScript _bskazfly_state173_getScript(BsScriptType);
extern BsScript _bskazfly_state174_getScript(BsScriptType);
extern BsScript _bskazfly_state175_getScript(BsScriptType);
extern BsScript _bskazfly_state176_getScript(BsScriptType);
extern BsScript _bskazfly_state177_getScript(BsScriptType);
extern BsScript _bskazfly_state178_getScript(BsScriptType);
extern BsScript _bskazfly_state179_getScript(BsScriptType);
extern BsScript _bskazfly_entrypoint_9(BsScriptType);
extern BsScript _bsbtrot_state17B_getScript(BsScriptType);
extern BsScript _bsbtrot_state17C_getScript(BsScriptType);
extern BsScript _bssnowball_entrypoint_11(BsScriptType);
extern BsScript _bssnowball_state17E_getScript(BsScriptType);
extern BsScript _bssnowball_state17F_getScript(BsScriptType);
extern BsScript _bssnowball_state180_getScript(BsScriptType);
extern BsScript _bssnowball_state181_getScript(BsScriptType);
extern BsScript _bssnowball_state182_getScript(BsScriptType);
extern BsScript _bssnowball_state183_getScript(BsScriptType);
extern BsScript _bssnowball_state184_getScript(BsScriptType);
extern BsScript _bssnowball_state185_getScript(BsScriptType);
extern BsScript _bskazshoesspringjump_getScript(BsScriptType);
extern BsScript _bskazshoessuckspline_state187_getScript(BsScriptType);
extern BsScript _bskazshoessuckspline_state188_getScript(BsScriptType);
extern BsScript _bsbreegullbash_getScript(BsScriptType);
extern BsScript _bsbkflamethrower_getScript(BsScriptType);
extern BsScript _bskazflamethrower_getScript(BsScriptType);
extern BsScript _bsbeefly_state18C_getScript(BsScriptType);
extern BsScript _bskazglide_state18D_getScript(BsScriptType);
extern BsScript _bskazglide_state18E_getScript(BsScriptType);
extern BsScript _bsledge_entrypoint_8(BsScriptType);

s32 bs_hasStateFlags(PlayerState *, BanjoStateId, s32);
void (*bs_getStateEndFunc(PlayerState*, BanjoStateId))(PlayerState*);
void (*bs_getStateInitFunc(PlayerState*, BanjoStateId))(PlayerState*);
void (*func_8009CB44(PlayerState*, BanjoStateId))(PlayerState*);
void (*bs_getStateUpdateFunc(PlayerState*, BanjoStateId))(PlayerState*);
BanjoStateType bs_getStateType(PlayerState*, s32);
void func_8009CBFC(PlayerState*);

#endif // __CORE2_1E76360_H__
