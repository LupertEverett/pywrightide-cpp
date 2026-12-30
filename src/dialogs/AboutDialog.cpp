#include "dialogs/AboutDialog.hpp"

#include <QBoxLayout>
#include <QPushButton>
#include <QtVersion>
#include <QFile>
#include <QTextStream>

static QString versionInfoText = "<h1>PyWright IDE</h1><h2>Version %1 (Experimental C++ build)</h2>";
static QString aboutText = "<p>This program aims to make developing PyWright games easier.</p>"
                        "<h3>Libraries Used:</h3>"
                        "<p><b>Qt:</b> %1</p>";
static QString linksText = "<h3><a href=\"https://github.com/LupertEverett/pywrightide-cpp/\">Project Homepage</a> | <a href=\"https://forums.court-records.net/viewtopic.php?f=36&t=33857\">Court Records Forums Thread</a></h3>";

AboutDialog::AboutDialog(QWidget* parent)
    : QDialog(parent),
      m_ideIconLabel(new QLabel(this)),
      m_versionInfoLabel(new QLabel(this)),
      m_aboutLabel(new QLabel(this)),
      m_linksLabel(new QLabel(this)),
      m_aboutPageWidget(new QWidget(this)),
      m_creditsPageWidget(new QWidget(this)),
      m_licensePageWidget(new QWidget(this)),
      m_creditsPageTextBrowser(new QTextBrowser(this)),
      m_licensePageTextBrowser(new QTextBrowser(this)),
      m_tabs(new QTabWidget(this)),
      m_buttonBox(new QDialogButtonBox(QDialogButtonBox::Ok))
{
    setWindowTitle("About PyWright IDE");

    QPixmap ideIcon("res/icons/ideicon.png");
    m_ideIconLabel->setPixmap(ideIcon);
    m_ideIconLabel->setFixedSize(ideIcon.width() + 2, ideIcon.height() + 2);

    m_versionInfoLabel->setText(versionInfoText.arg("2.0"));

    m_aboutLabel->setText(aboutText.arg(qVersion()));

    m_linksLabel->setText(linksText);
    m_linksLabel->setOpenExternalLinks(true);

    m_creditsPageTextBrowser->setReadOnly(true);
    m_creditsPageTextBrowser->setOpenExternalLinks(true);

    m_licensePageTextBrowser->setReadOnly(true);

    loadCredits();
    loadLicense();

    m_tabs->addTab(m_aboutPageWidget, "About");
    m_tabs->addTab(m_creditsPageWidget, "Credits");
    m_tabs->addTab(m_licensePageWidget, "License");

    connectSignalsAndSlots();
    prepareMainLayout();
}

void AboutDialog::connectSignalsAndSlots()
{
    connect(m_buttonBox->button(QDialogButtonBox::Ok), &QPushButton::pressed,
        this, &QDialog::accept);
}

void AboutDialog::prepareMainLayout()
{
    auto topLevelLayout = new QHBoxLayout();

    topLevelLayout->addWidget(m_ideIconLabel);
    topLevelLayout->addWidget(m_versionInfoLabel);

    // About page

    auto aboutPageLayout = new QVBoxLayout();

    aboutPageLayout->addWidget(m_aboutLabel);
    aboutPageLayout->addStretch();
    aboutPageLayout->addWidget(m_linksLabel);

    m_aboutPageWidget->setLayout(aboutPageLayout);

    // Credits page

    auto creditsPageLayout = new QVBoxLayout();

    creditsPageLayout->addWidget(m_creditsPageTextBrowser);
    creditsPageLayout->setContentsMargins(0, 0, 0, 0);

    m_creditsPageWidget->setLayout(creditsPageLayout);

    // License page

    auto licensePageLayout = new QVBoxLayout();

    licensePageLayout->addWidget(m_licensePageTextBrowser);
    licensePageLayout->setContentsMargins(0, 0, 0, 0);

    m_licensePageWidget->setLayout(licensePageLayout);

    // Main layout

    auto mainLayout = new QVBoxLayout();

    mainLayout->addLayout(topLevelLayout);
    mainLayout->addWidget(m_tabs);
    mainLayout->addWidget(m_buttonBox);

    mainLayout->setSizeConstraint(QLayout::SetFixedSize);

    setLayout(mainLayout);
}

void AboutDialog::loadCredits()
{
    QFile file{"CREDITS.md"};

    if (file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        m_creditsPageTextBrowser->setMarkdown(file.readAll());
        file.close();
    }
}

void AboutDialog::loadLicense()
{
    QFile file{"LICENSE"};

    if (file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        m_licensePageTextBrowser->setText(file.readAll());
        file.close();
    }
}
