#include "BuildInfo.h"

QString formatBuildType(const QString& type)
{
    if (type == "Debug") return "Debug";
    if (type == "Release") return "Release";
    if (type == "RelWithDebInfo") return "Release + Debug Info";
    if (type == "MinSizeRel") return "Min Size Release";
    return type;
}