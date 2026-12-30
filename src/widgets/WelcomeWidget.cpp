#include "widgets/WelcomeWidget.hpp"

#include "data/IDESettings.hpp"
#include "data/IconThemes.hpp"
#include "data/PyWrightGameInfo.hpp"
#include "data/PyWrightFolder.hpp"

#include "dialogs/NewGameDialog.hpp"
#include "dialogs/OpenGameDialog.hpp"

#include <QMessageBox>
#include <QFileDialog>
#include <QLabel>
#include <QPixmap>
#include <QLayout>

static QString welcomeLabelText = "<h1>Welcome to PyWright IDE!</h1>";
static QString folderDoesNotExistText = QString{"<b>Notice:</b> Last open game (%1)'s folder has been either moved or deleted. Please select a different folder from below."};

const auto fallbackGameIconPath = iconPathFromTheme(ICON_NAME_PYWRIGHT);

WelcomeWidget::WelcomeWidget(QWidget* parent)
    : QWidget(parent),
      m_infoLabel(new InfoBannerWidget("", this)),
      m_newGameButton(new QPushButton("Create New Game", this)),
      m_openGameButton(new QPushButton("Open Game", this)),
      m_settingsButton(new QPushButton("Settings", this)),
      m_aboutButton(new QPushButton("About", this)),
      m_alwaysAutoloadCheckBox(new QCheckBox("Always load the last opened game at startup (skips this screen)", this)),
      m_previousGamesList(new QTreeWidget(this)),
      m_ideIconLabel(new QLabel(this)),
      m_welcomeLabel(new QLabel(welcomeLabelText, this)),
      m_separatorLine(new QFrame(this))
{
    auto settings = IDESettings::getSettings();

    // Add only the game paths that still exist
    for (auto game : settings.getRecentGames())
    {
        auto gamePath = fs::path{game.toStdString()};

        if (fs::exists(gamePath) && fs::is_directory(gamePath))
            m_recentDocs.push_back(game);
    }

    m_infoLabel->setInfoText(folderDoesNotExistText.arg(settings.getAutoloadLastGamePath()));

    auto iconPixmap = QPixmap("res/icons/ideicon.png").scaled(48, 48);
    m_ideIconLabel->setPixmap(iconPixmap);
    m_ideIconLabel->setFixedSize(iconPixmap.width() + 2, iconPixmap.height() + 2);

    auto lastGamePath = fs::path{settings.getAutoloadLastGamePath().toStdString()};
    bool lastGameExists = fs::exists(lastGamePath) && fs::is_directory(lastGamePath);

    m_infoLabel->setVisible(!lastGamePath.empty() && !lastGameExists);

    // Left side buttons
    auto newGameIcon = iconPathFromTheme(ICON_NAME_NEW_GAME);
    m_newGameButton->setIcon(QIcon(newGameIcon));
    m_newGameButton->setStyleSheet("text-align: left");
    m_newGameButton->setFlat(true);

    auto openGameIcon = iconPathFromTheme(ICON_NAME_OPEN_GAME);
    m_openGameButton->setIcon(QIcon(openGameIcon));
    m_openGameButton->setStyleSheet("text-align: left");
    m_openGameButton->setFlat(true);

    auto settingsIcon = iconPathFromTheme(ICON_NAME_SETTINGS);
    m_settingsButton->setIcon(QIcon(settingsIcon));
    m_settingsButton->setStyleSheet("text-align: left");
    m_settingsButton->setFlat(true);

    auto aboutIcon = iconPathFromTheme(ICON_NAME_ABOUT);
    m_aboutButton->setIcon(QIcon(aboutIcon));
    m_aboutButton->setStyleSheet("text-align: left");
    m_aboutButton->setFlat(true);

    m_separatorLine->setFrameShape(QFrame::VLine);

    m_alwaysAutoloadCheckBox->setChecked(settings.getAutoloadLastGameCheck());

    m_previousGamesList->setColumnCount(3);
    m_previousGamesList->setHeaderLabels({"Name", "Author", "Path"});
    m_previousGamesList->setIconSize(QSize(64, 64));

    for (auto& path : m_recentDocs)
        addItemToModel(path);

    m_previousGamesList->resizeColumnToContents(0);
    m_previousGamesList->resizeColumnToContents(1);
    
    connectSignalsAndSlots();
    prepareLayout();
}

void WelcomeWidget::connectSignalsAndSlots()
{
    connect(m_newGameButton, &QPushButton::pressed,
        this, &WelcomeWidget::handleNewGameClicked);
    connect(m_openGameButton, &QPushButton::pressed,
        this, &WelcomeWidget::handleLoadGameClicked);
    connect(m_settingsButton, &QPushButton::pressed,
        this, [&]() { emit settingsSelected(); });
    connect(m_aboutButton, &QPushButton::pressed,
        this, [&]() { emit aboutSelected(); });
    connect(m_previousGamesList, &QTreeWidget::clicked,
        this, &WelcomeWidget::handleLoadSelectedClicked);
}

void WelcomeWidget::prepareLayout()
{
    auto buttonsLayout = new QVBoxLayout();
    auto previousGamesLayout = new QVBoxLayout();
    auto headerLayout = new QHBoxLayout();
    auto bodyLayout = new QHBoxLayout();
    auto mainLayout = new QVBoxLayout();

    headerLayout->addStretch();
    headerLayout->addWidget(m_ideIconLabel);
    headerLayout->addWidget(m_welcomeLabel);
    headerLayout->addStretch();

    buttonsLayout->addWidget(m_newGameButton);
    buttonsLayout->addWidget(m_openGameButton);
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(m_settingsButton);
    buttonsLayout->addWidget(m_aboutButton);

    previousGamesLayout->addWidget(new QLabel("Previous Games:"));
    previousGamesLayout->addWidget(m_previousGamesList);
    previousGamesLayout->addWidget(m_alwaysAutoloadCheckBox);

    bodyLayout->addSpacing(20);
    bodyLayout->addLayout(buttonsLayout);
    bodyLayout->addWidget(m_separatorLine);
    bodyLayout->addLayout(previousGamesLayout);
    bodyLayout->addSpacing(20);

    mainLayout->addSpacing(20);
    mainLayout->addLayout(headerLayout);
    mainLayout->addWidget(m_infoLabel);
    mainLayout->addLayout(bodyLayout);
    mainLayout->addSpacing(20);

    setLayout(mainLayout);
}

bool WelcomeWidget::isAutoloadCheckBoxTicked() const
{
    return m_alwaysAutoloadCheckBox->isChecked();
}

void WelcomeWidget::setAutoloadCheckBoxTicked(bool newValue)
{
    m_alwaysAutoloadCheckBox->setChecked(newValue);
}

void WelcomeWidget::emitGamePathSelected(const fs::path& path)
{
    auto settings = IDESettings::getSettings();

    settings.setAutoloadLastGameCheck(m_alwaysAutoloadCheckBox->isChecked());
    if (m_alwaysAutoloadCheckBox->isChecked())
        settings.setAutoloadLastGamePath(QString{path.c_str()});

    emit gamePathSelected(path);
}

void WelcomeWidget::addItemToModel(QString& text)
{
    QPixmap iconPixmap;

    auto path = fs::path{text.toStdString()};

    auto gameData = PyWrightGameInfo::loadFromFolder(path).getGameDataInfo();

    // Try to load game's icon
    // Use the fallback icon if loading fails

    auto iconPath = path / gameData.gameIconPath;

    if (!gameData.gameIconPath.empty() && fs::exists(iconPath) && fs::is_regular_file(iconPath))
        iconPixmap = QPixmap(QString{iconPath.c_str()});
    else
        iconPixmap = QPixmap(fallbackGameIconPath);

    if (gameData.gameTitle.isEmpty())
        gameData.gameTitle = QString{path.stem().c_str()};

    if (gameData.gameAuthor.isEmpty())
        gameData.gameAuthor = "Unknown Author";

    auto newRow = new QTreeWidgetItem();
    newRow->setIcon(0, QIcon(iconPixmap));
    newRow->setText(0, gameData.gameTitle);
    newRow->setText(1, gameData.gameAuthor);
    newRow->setText(2, text);

    m_previousGamesList->addTopLevelItem(newRow);
}

void WelcomeWidget::handleNewGameClicked()
{
    auto newGameDialog = new NewGameDialog("", this);

    if (newGameDialog->exec())
    {
        auto gamePath = newGameDialog->getNewGame()->getGamePath();

        if (!m_recentDocs.contains(QString{gamePath.c_str()}))
        {
            m_recentDocs.insert(0, QString{gamePath.c_str()});
            auto settings = IDESettings::getSettings();

            settings.setRecentGames(m_recentDocs);
        }

        emitGamePathSelected(gamePath);
    }
}

void WelcomeWidget::handleLoadGameClicked()
{
    auto picker = QFileDialog::getExistingDirectory(this);

    if (!picker.isEmpty())
    {
        auto pickerPath = fs::path{picker.toStdString()};

        if (PyWrightGameInfo::isValidGameFolder(pickerPath))
        {
            if (!m_recentDocs.contains(picker))
            {
                m_recentDocs.insert(0, picker);
                auto settings = IDESettings::getSettings();

                settings.setRecentGames(m_recentDocs);
            }

            emitGamePathSelected(pickerPath);
        }
        else if (isValidPyWrightFolder(pickerPath))
        {
            auto openGameDialog = new OpenGameDialog(pickerPath, this);

            if (openGameDialog->exec())
            {
                auto finalPath = pickerPath / "games" / openGameDialog->getSelectedGamePath();

                if (!m_recentDocs.contains(QString{finalPath.c_str()}))
                {
                    m_recentDocs.insert(0, QString{finalPath.c_str()});
                    auto settings = IDESettings::getSettings();

                    settings.setRecentGames(m_recentDocs);
                }

                emitGamePathSelected(finalPath);
            }
        }
        else
            QMessageBox::critical(this, "Error", "Could not find a PyWright game!");
    }
}

void WelcomeWidget::handleLoadSelectedClicked()
{
    auto indexes = m_previousGamesList->selectionModel()->selectedIndexes();

    if (indexes.isEmpty())
        return;

    auto idx = indexes[0].row();

    auto gamePath = m_recentDocs[idx];

    // Move selected path to the top
    m_recentDocs.move(idx, 0);

    emitGamePathSelected(fs::path{gamePath.toStdString()});
}
