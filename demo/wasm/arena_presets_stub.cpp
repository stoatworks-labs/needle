// The browser demo builds the plugin class from a hand-kept source list,
// without CMake, so it has none of the presets CMake compiles in
// (cmake/ArenaPresets.cmake generates that file). The plugin's constructor
// still calls installBundled, so this stands in for it: a browser has no
// Resolume preset folder to write into.
#include "ArenaPresets.h"

namespace stoatworks
{
namespace arena_presets
{
void installBundled( LogFn ) {}
} // namespace arena_presets
} // namespace stoatworks
