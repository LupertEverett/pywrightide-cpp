#pragma once

#include <QPushButton>
#include <QLabel>
#include <QFrame>

class InfoBannerWidget : public QFrame
{
    Q_OBJECT

    public:
        InfoBannerWidget(const QString& text, QWidget* parent = nullptr);

        void setInfoText(const QString& newText);

    private:
        void connectSignalsAndSlots();
        void prepareLayout();

        QLabel* m_infoLabel;
        QPushButton* m_quitButton;
};
