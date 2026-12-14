#include <Geode/Geode.hpp>
using namespace geode::prelude;

$on_mod(Loaded) {
    log::info("Hilo Hack v0.5.3 loaded (EXPERIMENTAL / BLOCKED).");
    log::warn("Do not use on a valuable save: key-balance corruption and chest persistence are unresolved.");
}
