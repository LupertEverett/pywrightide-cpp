#include "data/ColorThemes.hpp"
#include "data/IDESettings.hpp"

#include <QDir>
#include <filesystem>
#include <qfiledevice.h>
#include <stdexcept>

#include <QFile>
#include <QTextStream>

QStringList queryColorThemes()
{
    QStringList result;

    for (auto& dir_entry : fs::directory_iterator(fs::path{"res/colorthemes"}))
    {
        if (dir_entry.is_directory() && isValidColorThemeFolder(dir_entry.path()))
            result.push_back(QString{dir_entry.path().stem().c_str()});
    }

    return result;
}

bool isValidColorThemeFolder(const fs::path& folderPath)
{
    auto themeFileName = folderPath / "theme.css";

    return fs::exists(themeFileName) && fs::is_regular_file(themeFileName);
}

void setColorTheme(const QString& colorThemeName)
{
    auto folderPath = fs::path{"res/colorthemes"};
    folderPath /= colorThemeName.toStdString();

    if (!isValidColorThemeFolder(folderPath))
        throw new std::runtime_error("Color Theme " + colorThemeName.toStdString() + " not found!");

    auto settings = IDESettings::getSettings();

    settings.setColorTheme(colorThemeName);
}

QString getColorThemePath()
{
    auto settings = IDESettings::getSettings();

    auto colorThemeName = settings.getColorTheme();

    auto folderPath = fs::path{"res/colorthemes"} / colorThemeName.toStdString();

    if (!isValidColorThemeFolder(folderPath))
        throw new std::runtime_error("Color Theme " + colorThemeName.toStdString() + " not found!");

    QDir::setSearchPaths("themefolder", {folderPath.c_str()});
    return QString{(folderPath / "theme.css").c_str()};
}

QString loadCurrentColorTheme()
{
    auto settings = IDESettings::getSettings();

    auto currentColorTheme = settings.getColorTheme();

    if (currentColorTheme == "System Theme")
        return "";

    QString result = "";

    QFile themeFile{getColorThemePath()};

    if (themeFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream in(&themeFile);
        result += in.readAll();
        themeFile.close();
    }

#if !defined(WIN32) && !defined(__APPLE__)
    // Check for Linux-specific overrides and load them
    // Dark theme kinda requires it
    auto linuxOverridePath = fs::path{"res/colorthemes"} / currentColorTheme.toStdString() / "theme_linux.css";

    if (fs::exists(linuxOverridePath) && fs::is_regular_file(linuxOverridePath))
    {
        QFile linuxThemeFile{linuxOverridePath};

        if (linuxThemeFile.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            QTextStream in(&linuxThemeFile);
            result += in.readAll();
            linuxThemeFile.close();
        }
    }
#endif

    return result;
}
