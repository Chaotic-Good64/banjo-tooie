#include <filesystem>
#include <unordered_set>
#include <fstream>

#include "fmt/core.h"
#include "fmt/ostream.h"

#include "tooie_utils.h"

// These entrypoints have an xori instead of an addi after them for some reason.
// Until a reason is found, a fixed list of which entrypoints to do this for will be used
// to determine which instruction to emit during syscall table generation.
// TODO pull this from a file
std::unordered_set<std::string> xori_entrypoints{
    "baattach_getStructSize",
    "baattach_reset",
    "bababykaz_getStructSize",
    "bababykaz_initState",
    "babackpack_get_size",
    "babackpack_reset",
    "babee_getStructSize",
    "baboost_getStructSize",
    "baboost_reset",
    "babounce_getStructSize",
    "babounce_start",
    "bacough_getStructSize",
    "bacough_init",
    "bapackctrl_getStructSize",
    "bapackctrl_init",
    "babuzz_getStructSize",
    "babuzz_initSound",
    "badrone_getStructSize",
    "badronemem_entrypoint_3",
    "baduo_getStructSize",
    "baduo_init",
    "badust_getStructSize",
    "badust_init",
    "baeggsetup_getStructSize",
    "baeggaim_getStructSize",
    "baeggaim_start",
    "baeggcursor_getStructSize",
    "baeggcursor_init",
    "baeggfire_getStructSize",
    "baeggfire_reset",
    "baflameline_getStructSize",
    "baflamethrower_getStructSize",
    "bafpctrl_getStructSize",
    "bafpctrl_init",
    "bahold_getStructSize",
    "bahold_init",
    "bakaztorpedo_getStructSize",
    "bamoveledge_getStructSize",
    "bamoveledge_entrypoint_2",
    "bamum_getStructSize",
    "bamum_reset",
    "bapulse_getStructSize",
    "bapulse_entrypoint_3",
    "bareact_getStructSize",
    "basetup_entrypoint_4",
    "bashoes_getStructSize",
    "bashoes_init",
    "basquash_getStructSize",
    "basquash_entrypoint_2",
    "basnowball_getStructSize",
    "baspin_getStructSize",
    "bastatemem_reset",
    "basub_getStructSize",
    "baswim_getStructSize",
    "batimer_get_size",
    "batranslate_getStructSize",
    "batranslate_entrypoint_2",
    "bavan_getStructSize",
    "bawandglow_getStructSize",
    "bawasher_getStructSize",
    "bawobble_getStructSize",
    "bainvisible_getStructSize",
    "bainvisible_reset",
    "badeathmatch_init",
    "cosectionstor_defragment",
    "gccubeDll_init",
    "gcwater_updateFlag",
    "gclightsDll_initLighting",
    "gcmapDll_updateLighting",
    "gcgamefix_apply",
    "gcgamefix_awardJinjoFamilies",
    "glreflight_entrypoint_0",
    "gleeprom_getData",
    "gldbDll_loadAsset",
    "gldbDll_restoreFlags",
    "gldbDll_entrypoint_2",
    "fxsparkle_createEmitter",
    "fxstep_init",
    "fxspgold_createEmitter",
    "ncbastring_getStructSize",
    "ncbaspiral_getStructSize",
    "ncbapan_getStructSize",
    "ncbaclimb_getStructSize",
    "ncbadie_getStructSize",
    "ncbadive_getStructSize",
    "ncbafly_getStructSize",
    "ncbajig_getStructSize",
    "ncbaswim_getStructSize",
    "ncbafixpos_getStructSize",
    "ncbadolly_getStructSize",
    "ncbaspline_getStructSize",
    "ncbaspline_resetState",
    "ncba1p_getSize",
    "ncstart_findStartPosition",
    "ncbawaypoint_getStructSize",
    "ncbapivot_getStructSize",
    "ncbatarget_getStructSize",
};

int main(int argc, char** argv) {
    if (argc != 2) {
        fmt::print(stderr,
            "Builds the syscall table for Banjo-Tooie.\n"
            "Usage: {} [output asm path]\n", argv[0]);
        return EXIT_SUCCESS;
    }
    
    std::vector<Segment> overlays = read_config("overlays.us.toml");
    
    std::string output_path = std::string{argv[1]} + "/";
    std::filesystem::create_directories(output_path);
        
    std::ofstream overlay_syscalls{output_path + "overlay_syscalls.s"};
    fmt::print(overlay_syscalls, 
        ".include \"macro.inc\"\n"
        "\n"
        ".text\n"
        "\n"
        "dlabel overlay_syscalls\n"
        "    syscall 0\n"
        "    addi $t0, $zero, 0x0\n"
        "\n");
    
    for (size_t overlay_index = 0; overlay_index < overlays.size(); overlay_index++) {
        const auto& ovl = overlays[overlay_index];
            
        for (size_t entrypoint_index = 0; entrypoint_index < ovl.entrypoints.size(); entrypoint_index++) {
            const auto& entrypoint = ovl.entrypoints[entrypoint_index];
            bool xori = xori_entrypoints.contains(entrypoint.name);

            fmt::print(overlay_syscalls,
                "glabel _{0}\n"
                "    syscall {1}\n"
                "    {3} $t0, $zero, 0x{2:X}\n"
                "endlabel _{0}\n"
                "\n",
                entrypoint.name, overlay_index + 1, entrypoint_index * sizeof(uint32_t), xori ? "xori" : "addi");
        }
    }

    fmt::print(overlay_syscalls,
        "dlabel overlay_syscalls_end\n"
        "    syscall {}\n"
        "    addi $t0, $zero, 0x0\n", overlays.size() + 1);
}
