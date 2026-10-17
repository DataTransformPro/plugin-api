#ifndef DTP_SCRIPTLANGUAGE_H
#define DTP_SCRIPTLANGUAGE_H

#include <QtGlobal>

namespace api {

// Values are part of the plugin ABI: never reorder or renumber, only append.
enum class ScriptLanguage : quint8 {
    None = 0,
    R = 1,
    Python = 2,
    Shell = 3,
};

}  // namespace api

#endif  // DTP_SCRIPTLANGUAGE_H
