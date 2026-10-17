#ifndef DTP_SCRIPTLANGUAGE_H
#define DTP_SCRIPTLANGUAGE_H

#include <cstdint>

namespace api {

// Values are part of the plugin ABI: never reorder or renumber, only append.
enum class ScriptLanguage : std::uint8_t {
    None = 0,
    R = 1,
    Python = 2,
    Shell = 3,
};

}  // namespace api

#endif  // DTP_SCRIPTLANGUAGE_H
