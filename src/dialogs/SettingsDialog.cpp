#include "dialogs/SettingsDialog.hpp"
#include "data/IDESettings.hpp"
#include "data/IconThemes.hpp"
#include "data/ColorThemes.hpp"

#include <QBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QMessageBox>

SettingsDialog::SettingsDialog(QWidget* parent)
    : QDialog(parent),
      m_generalGroupBox(new QGroupBox("General", this)),
      m_editorGroupBox(new QGroupBox("Editor", this)),
      m_imageViewerGroupBox(new QGroupBox("Image Viewer", this)),
      m_advancedGroupBox(new QGroupBox("Advanced", this)),
      m_autoloadLastCheckBox(new QCheckBox("Restore the last open game and tabs on startup", this)),
      m_iconThemeComboBox(new QComboBox(this)),
      m_colorThemeComboBox(new QComboBox(this)),
      m_editorThemeComboBox(new QComboBox(this)),
      m_colorEditorDialogButton(new QPushButton("Color Editor...", this)),
      m_enableWordWrapCheckBox(new QCheckBox("Enable word wrapping", this)),
      m_highlightMatchingTextCheckBox(new QCheckBox("Highlight other occurrences of the selected text", this)),
      m_highlightStyleComboBox(new QComboBox(this)),
      m_enableAutocompletionCheckBox(new QCheckBox("Enable autocompletion suggestions", this)),
      m_autocompletionThresholdSpinBox(new QSpinBox(this)),
      m_fontNameComboBox(new QFontComboBox(this)),
      m_fontSizeSpinBox(new QSpinBox(this)),
      m_boldToggleButton(new QPushButton("B", this)),
      m_zoomStyleComboBox(new QComboBox(this)),
      m_resetSettingsButton(new QPushButton("Reset All Settings", this)),
      m_dialogButtonBox(new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel | QDialogButtonBox::Apply, this))
{
    setWindowTitle("PyWright IDE Settings");

    auto& settings = IDESettings::getSettings();

    m_autoloadLastCheckBox->setChecked(settings.getAutoloadLastGameCheck());

    m_iconThemeComboBox->addItems(queryIconThemes());
    m_iconThemeComboBox->setCurrentText(settings.getIconTheme());

    m_colorThemeComboBox->addItem("System Theme");
    m_colorThemeComboBox->addItems(queryColorThemes());
    setCurrentColorThemeInColorComboBox();

    m_enableWordWrapCheckBox->setChecked(settings.getEditorEnableWordWrap());
    m_enableAutocompletionCheckBox->setChecked(settings.getEnableAutocompletion());

    m_autocompletionThresholdSpinBox->setValue(settings.getAutocompletionTriggerThreshold());
    m_autocompletionThresholdSpinBox->setMinimum(1);
    m_autocompletionThresholdSpinBox->setMaximum(10);
    m_autocompletionThresholdSpinBox->setEnabled(m_enableAutocompletionCheckBox->isChecked());

    auto currentFont = QFont(settings.getFontName(), settings.getFontSize());
    m_fontNameComboBox->setCurrentFont(currentFont);
    
    m_fontSizeSpinBox->setValue(settings.getFontSize());
    m_fontSizeSpinBox->setMinimum(8);
    m_fontSizeSpinBox->setMaximum(72);
    m_fontSizeSpinBox->setToolTip("Font Size");

    m_boldToggleButton->setCheckable(true);
    auto font = m_boldToggleButton->font();
    font.setBold(true);
    m_boldToggleButton->setFont(font);
    m_boldToggleButton->setFixedWidth(30);
    m_boldToggleButton->setToolTip("Bold");
    m_boldToggleButton->setChecked(settings.getFontBoldness());

    m_highlightMatchingTextCheckBox->setChecked(settings.getHighlightMatchingText());

    m_highlightStyleComboBox->addItems({"Hollow", "Filled"});
    m_highlightStyleComboBox->setCurrentIndex(settings.getHighlightFillRect());

    m_zoomStyleComboBox->addItems({"MouseWheel", "Ctrl + MouseWheel"});
    m_zoomStyleComboBox->setCurrentIndex(settings.getImageViewerZoomStyle());

    connectSignalsAndSlots();
    prepareMainLayout();
}

void SettingsDialog::connectSignalsAndSlots()
{
    connect(m_enableAutocompletionCheckBox, &QCheckBox::checkStateChanged,
        this, &SettingsDialog::handleAutosuggestionsCheckBoxStateChanged);
    connect(m_colorEditorDialogButton, &QPushButton::pressed,
        this, &SettingsDialog::handleColorEditorButtonClicked);
    connect(m_resetSettingsButton, &QPushButton::pressed,
        this, &SettingsDialog::handleResetSettingsClicked);
    connect(m_dialogButtonBox->button(QDialogButtonBox::Ok), &QPushButton::pressed,
        this, &SettingsDialog::handleAccept);
    connect(m_dialogButtonBox->button(QDialogButtonBox::Cancel), &QPushButton::pressed,
        this, &QDialog::reject);
    connect(m_dialogButtonBox->button(QDialogButtonBox::Apply), &QPushButton::pressed,
        this, &SettingsDialog::handleApply);
}

void SettingsDialog::prepareMainLayout()
{
    // General group box
    auto generalGroupLayout = new QVBoxLayout();

    auto themeSelectionLayout = new QGridLayout();

    themeSelectionLayout->addWidget(new QLabel("Icon Theme:"), 0, 0);
    themeSelectionLayout->addWidget(m_iconThemeComboBox, 0, 1);

    themeSelectionLayout->addWidget(new QLabel("Color Theme:"), 1, 0);
    themeSelectionLayout->addWidget(m_colorThemeComboBox, 1, 1);

    generalGroupLayout->addWidget(m_autoloadLastCheckBox);
    generalGroupLayout->addLayout(themeSelectionLayout);

    m_generalGroupBox->setLayout(generalGroupLayout);

    // Editor group box
    auto editorGroupLayout = new QVBoxLayout();

    auto suggestionsLayout = new QHBoxLayout();

    suggestionsLayout->addWidget(new QLabel("Suggestions dialog trigger threshold:"));
    suggestionsLayout->addStretch();
    suggestionsLayout->addWidget(m_autocompletionThresholdSpinBox);
    suggestionsLayout->addWidget(new QLabel("character(s)"));

    auto fontLayout = new QHBoxLayout();

    fontLayout->addWidget(new QLabel("Font:"));
    fontLayout->addStretch();
    fontLayout->addWidget(m_fontNameComboBox);
    fontLayout->addWidget(m_fontSizeSpinBox);
    fontLayout->addWidget(m_boldToggleButton);

    auto editorColorLayout = new QHBoxLayout();

    editorColorLayout->addWidget(new QLabel("Editor Color Theme:"));
    editorGroupLayout->addStretch();
    editorColorLayout->addWidget(m_editorThemeComboBox);
    editorColorLayout->addWidget(m_colorEditorDialogButton);

    auto highlightLayout = new QHBoxLayout();

    highlightLayout->addWidget(new QLabel("Matching text highlight style:"));
    highlightLayout->addStretch();
    highlightLayout->addWidget(m_highlightStyleComboBox);

    editorGroupLayout->addWidget(m_enableWordWrapCheckBox);
    editorGroupLayout->addWidget(m_enableAutocompletionCheckBox);
    editorGroupLayout->addLayout(suggestionsLayout);
    editorGroupLayout->addLayout(fontLayout);
    editorGroupLayout->addLayout(editorColorLayout);
    editorGroupLayout->addWidget(m_highlightMatchingTextCheckBox);
    editorGroupLayout->addLayout(highlightLayout);

    m_editorGroupBox->setLayout(editorGroupLayout);

    // Image Viewer group box

    auto imageViewerGroupLayout = new QHBoxLayout();

    imageViewerGroupLayout->addWidget(new QLabel("Zoom with:"));
    imageViewerGroupLayout->addStretch();
    imageViewerGroupLayout->addWidget(m_zoomStyleComboBox);

    m_imageViewerGroupBox->setLayout(imageViewerGroupLayout);

    // Advanced group box

    auto advancedGroupLayout = new QHBoxLayout();

    advancedGroupLayout->addWidget(m_resetSettingsButton);
    advancedGroupLayout->addStretch();

    m_advancedGroupBox->setLayout(advancedGroupLayout);

    // Main layout

    auto mainLayout = new QVBoxLayout();

    mainLayout->addWidget(m_generalGroupBox);
    mainLayout->addWidget(m_editorGroupBox);
    mainLayout->addWidget(m_imageViewerGroupBox);
    mainLayout->addWidget(m_advancedGroupBox);
    mainLayout->addWidget(m_dialogButtonBox);

    mainLayout->setSizeConstraint(QLayout::SetFixedSize);

    setLayout(mainLayout);
}

void SettingsDialog::setCurrentColorThemeInColorComboBox()
{
    auto settings = IDESettings::getSettings();
    auto foundIdx = m_colorThemeComboBox->findText(settings.getColorTheme());

    if (foundIdx != -1)
        m_colorThemeComboBox->setCurrentIndex(foundIdx);
}

void SettingsDialog::setEditorThemeInEditorComboBox()
{

}

void SettingsDialog::queryAvailableEditorThemes()
{

}

void SettingsDialog::getSettings()
{
    const auto& settings = IDESettings::getSettings();

    m_autoloadLastCheckBox->setChecked(settings.getAutoloadLastGameCheck());
    // Icon theme...
    m_enableWordWrapCheckBox->setChecked(settings.getEditorEnableWordWrap());
    m_enableAutocompletionCheckBox->setChecked(settings.getEnableAutocompletion());
    m_autocompletionThresholdSpinBox->setEnabled(m_enableAutocompletionCheckBox->isChecked());
    auto currentFont = QFont(settings.getFontName(), settings.getFontSize());
    m_fontNameComboBox->setCurrentFont(currentFont);
    m_fontSizeSpinBox->setValue(settings.getFontSize());
    m_boldToggleButton->setChecked(settings.getFontBoldness());
    m_highlightMatchingTextCheckBox->setChecked(settings.getHighlightMatchingText());
    m_highlightStyleComboBox->setCurrentIndex(settings.getHighlightFillRect());
    m_zoomStyleComboBox->setCurrentIndex(settings.getImageViewerZoomStyle());
}

void SettingsDialog::handleAutosuggestionsCheckBoxStateChanged(Qt::CheckState state)
{
    m_autocompletionThresholdSpinBox->setEnabled(m_enableAutocompletionCheckBox->isChecked());
}

void SettingsDialog::handleColorEditorButtonClicked()
{

}

void SettingsDialog::handleResetSettingsClicked()
{
    auto confirmPrompt = QMessageBox::question(
        this, "Confirm Reset",
        "Are you sure you want to reset ALL settings?<br><b>Note: This will also clear the recently opened folders list!</b>",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );

    if (confirmPrompt == QMessageBox::Yes)
    {
        auto settings = IDESettings::getSettings();
        settings.resetSettings();
        getSettings();
    }
}

void SettingsDialog::handleApply()
{

}

void SettingsDialog::handleAccept()
{
    handleApply();
    accept();
}
