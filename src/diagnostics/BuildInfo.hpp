#pragma once
#include <string_view>
namespace hilochestlab::diagnostics {
#if defined(GEODE_IS_WINDOWS)
inline constexpr std::string_view platform = "Windows";
#elif defined(GEODE_IS_ANDROID)
inline constexpr std::string_view platform = "Android";
#else
inline constexpr std::string_view platform = "Unknown/other";
#endif
inline constexpr std::string_view target_game_version = "2.2091";
inline constexpr std::string_view target_geode_version = "6.0.0";
}
