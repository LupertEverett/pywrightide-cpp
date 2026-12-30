#pragma once

#include <QDialog>
#include <QGroupBox>
#include <QCheckBox>
#include <QComboBox>
#include <QSpinBox>
#include <QDialogButtonBox>
#include <QFontComboBox>
#include <QPushButton>


class SettingsDialog : public QDialog
{
    Q_OBJECT

    public:
        SettingsDialog(QWidget* parent = nullptr);

    signals:
        void settingsChanged();

    private:
        void connectSignalsAndSlots();
        void prepareMainLayout();
        void setCurrentColorThemeInColorComboBox();
        void setEditorThemeInEditorComboBox();
        void queryAvailableEditorThemes();
        void getSettings();

        QGroupBox* m_generalGroupBox;
        QGroupBox* m_editorGroupBox;
        QGroupBox* m_imageViewerGroupBox;
        QGroupBox* m_advancedGroupBox;
        QCheckBox* m_autoloadLastCheckBox;
        QComboBox* m_iconThemeComboBox;
        QComboBox* m_colorThemeComboBox;
        QComboBox* m_editorThemeComboBox;
        QPushButton* m_colorEditorDialogButton;
        QCheckBox* m_enableWordWrapCheckBox;
        QCheckBox* m_highlightMatchingTextCheckBox;
        QComboBox* m_highlightStyleComboBox;
        QCheckBox* m_enableAutocompletionCheckBox;
        QSpinBox* m_autocompletionThresholdSpinBox;
        QFontComboBox* m_fontNameComboBox;
        QSpinBox* m_fontSizeSpinBox;
        QPushButton* m_boldToggleButton;
        QComboBox* m_zoomStyleComboBox;
        QPushButton* m_resetSettingsButton;
        QDialogButtonBox* m_dialogButtonBox;

    private slots:
        void handleAutosuggestionsCheckBoxStateChanged(Qt::CheckState state);
        void handleColorEditorButtonClicked();
        void handleResetSettingsClicked();
        void handleApply();
        void handleAccept();
};
