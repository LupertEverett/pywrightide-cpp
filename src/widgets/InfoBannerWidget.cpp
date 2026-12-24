#include "widgets/InfoBannerWidget.hpp"

#include <QLayout>

InfoBannerWidget::InfoBannerWidget(const QString& text, QWidget* parent)
    : QFrame(parent),
      m_infoLabel(new QLabel(text, this)),
      m_quitButton(new QPushButton(this))
{
    setObjectName("InfoBox");

    m_quitButton->setText("X");
    m_quitButton->setFixedWidth(25);
    m_quitButton->setFlat(true);
    m_quitButton->setToolTip("Dismiss");

    setStyleSheet("QFrame#InfoBox {"
            "background-color: #62fcd8;"
            "border: 1px solid #1bd3a8;"
            "border-radius: 4px;"
        "}"
    );

    m_quitButton->setStyleSheet("QPushButton:hover {"
            "color: white;"
            "background-color: #e52d3d;"
            "border: 1px solid #ef1527;"
            "border-radius: 4px;"
        "}"
        "QPushButton:pressed {"
            "color: white;"
            "background-color: #ef1527;"
            "border: 1px solid #e52d3d;"
            "border-radius: 4px;"
        "}"
    );

    setFrameStyle(QFrame::StyledPanel);
    
    connectSignalsAndSlots();
    prepareLayout();
}

void InfoBannerWidget::connectSignalsAndSlots()
{
    connect(m_quitButton, &QPushButton::pressed,
        this, &InfoBannerWidget::hide);
}

void InfoBannerWidget::prepareLayout()
{
    auto mainLayout = new QHBoxLayout();

    mainLayout->addWidget(m_infoLabel);
    mainLayout->addStretch();
    mainLayout->addWidget(m_quitButton);

    setLayout(mainLayout);
}

void InfoBannerWidget::setInfoText(const QString& newText)
{
    m_infoLabel->setText(newText);
}
