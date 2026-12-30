#pragma once

#include <QDialog>
#include <QLabel>
#include <QTextBrowser>
#include <QTabWidget>
#include <QDialogButtonBox>

class AboutDialog : public QDialog
{
    Q_OBJECT

    public:
        AboutDialog(QWidget* parent = nullptr);

    private:
        void connectSignalsAndSlots();
        void prepareMainLayout();
        void loadCredits();
        void loadLicense();

        QLabel* m_ideIconLabel;
        QLabel* m_versionInfoLabel;
        QLabel* m_aboutLabel;
        QLabel* m_linksLabel;
        QWidget* m_aboutPageWidget;
        QWidget* m_creditsPageWidget;
        QWidget* m_licensePageWidget;
        QTextBrowser* m_creditsPageTextBrowser;
        QTextBrowser* m_licensePageTextBrowser;
        QTabWidget* m_tabs;
        QDialogButtonBox* m_buttonBox;
};
