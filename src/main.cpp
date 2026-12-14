#include <Geode/Geode.hpp>
using namespace geode::prelude;

$on_mod(Loaded) {
    log::info("Hilo Hack v0.5.5 loaded (ANDROID32 DIAGNOSTIC ONLY).");
    log::warn("No chest bypass is enabled. Stat reads and writes pass through unchanged.");
}
