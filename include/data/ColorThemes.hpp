#pragma once

#include <QString>
#include <QStringList>

#include <filesystem>

namespace fs = std::filesystem;

QStringList queryColorThemes();
bool isValidColorThemeFolder(const fs::path& folderPath);
void setColorTheme(const QString& colorThemeName);
QString getColorThemePath();
QString loadCurrentColorTheme();
