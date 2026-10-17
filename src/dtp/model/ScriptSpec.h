
#ifndef DTP_SCRIPTSPEC_H
#define DTP_SCRIPTSPEC_H

#include "ScriptLanguage.h"

#include <QString>

namespace api {

/**
 * Details required to generate a Script, excluding summary data
 */
struct ScriptSpec {
    static constexpr quint16 version = 1;
    QString dataframe;
    QString filePath;
    QString delimiter;
    ScriptLanguage language{ScriptLanguage::None};
    QString languageVersion;
};

}  // namespace api


#endif  // DTP_SCRIPTSPEC_H
