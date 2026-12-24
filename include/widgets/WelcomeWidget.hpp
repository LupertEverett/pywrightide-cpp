#pragma once

#include "InfoBannerWidget.hpp"

#include <QPushButton>
#include <QCheckBox>
#include <QTreeWidget>
#include <QFrame>
#include <QStringList>

#include <filesystem>

namespace fs = std::filesystem;

class WelcomeWidget : public QWidget
{
    Q_OBJECT

    public:
        WelcomeWidget(QWidget* parent = nullptr);

        bool isAutoloadCheckBoxTicked() const;
        void setAutoloadCheckBoxTicked(bool newValue);

    signals:
        void gamePathSelected(const fs::path& path);
        void settingsSelected();
        void aboutSelected();

    private:
        void connectSignalsAndSlots();
        void prepareLayout();
        void emitGamePathSelected(const fs::path& path);
        void addItemToModel(QString& text);

        InfoBannerWidget* m_infoLabel;
        QPushButton* m_newGameButton;
        QPushButton* m_openGameButton;
        QPushButton* m_settingsButton;
        QPushButton* m_aboutButton;
        QCheckBox* m_alwaysAutoloadCheckBox;
        QTreeWidget* m_previousGamesList;
        QStringList m_recentDocs;
        QLabel* m_ideIconLabel;
        QLabel* m_welcomeLabel;
        QFrame* m_separatorLine;
    
    private slots:
        void handleNewGameClicked();
        void handleLoadGameClicked();
        void handleLoadSelectedClicked();
};
