#include <Geode/Geode.hpp>

using namespace geode::prelude;

$on_mod(Loaded) {
    bool const preserve = Mod::get()->getSavedValue<bool>(
        "preserve-bypassed-chest-records", false
    );

    log::info(
        "[HiloHack] Hilo Hack v0.6.1 loaded (Android32). preserveChestRecords={}",
        preserve
    );
}
