#include "widgets/ImageViewerWidget.hpp"
#include "data/IDESettings.hpp"

#include <QImageReader>
#include <QMessageBox>
#include <QScrollBar>

#include <memory>
#include <cmath>

ImageViewerWidget::ImageViewerWidget(const fs::path& imagePath, QWidget* parent)
    : QGraphicsView(parent),
      m_graphicsScene(new QGraphicsScene()),
      m_photo(new QGraphicsPixmapItem())
{
    m_imageInfo.imagePath = imagePath;

    m_graphicsScene->addItem(m_photo);
    setScene(m_graphicsScene);

    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);
    setBackgroundRole(QPalette::Dark);
    setDragMode(QGraphicsView::ScrollHandDrag);

    if (!imagePath.empty())
        loadImage();
}

fs::path ImageViewerWidget::getImagePath()
{
    return m_imageInfo.imagePath;
}

void ImageViewerWidget::loadImage()
{
    auto reader = std::make_unique<QImageReader>(QString{m_imageInfo.imagePath.c_str()});
    reader->setAutoTransform(true);

    m_image = reader->read();

    if (m_image.isNull())
    {
        auto error = reader->errorString();
        QMessageBox::critical(this,
            "Error",
            QString{"Cannot read the image file %1. Error: %2"}.arg(m_imageInfo.imagePath.c_str(), error)
        );
        return;
    }

    m_imageInfo.imageWidth = m_image.width();
    m_imageInfo.imageHeight = m_image.height();
    m_imageInfo.zoomLevel = 1;

    m_photo->setPixmap(QPixmap::fromImage(m_image));
}

void ImageViewerWidget::wheelEvent(QWheelEvent *event)
{
    // MouseWheel events are managed in event() instead
    event->ignore();
}

bool ImageViewerWidget::event(QEvent *event)
{
    if (event->type() == QEvent::NativeGesture)
    {
        auto gestureEvent = static_cast<QNativeGestureEvent*>(event);
        auto gestureType = gestureEvent->gestureType();

        if (gestureType == Qt::ZoomNativeGesture)
            return onNativeZoomGestureEvent(gestureEvent);
    }

    if (event->type() == QEvent::Wheel)
    {
        handleWheelEvent(static_cast<QWheelEvent*>(event));
        return true;
    }

    return QGraphicsView::event(event);
}

void ImageViewerWidget::handleWheelEvent(QWheelEvent *event)
{
    bool hasShift = event->modifiers() & Qt::ShiftModifier;
    bool hasControl = event->modifiers() & Qt::ControlModifier;

    if (hasShift || hasControl != IDESettings::getSettings().getImageViewerZoomStyle())
    {
        QPoint delta;

        if (!event->pixelDelta().isNull())
            delta = event->pixelDelta();
        else
            delta = event->angleDelta();

        auto x = delta.x();
        auto y = delta.y();

        if (hasShift)
        {
            std::swap(x, y);
            y = -y;
        }
        
        doPanning(x, y);
    }
    else
    {
        // Zoom
        auto zoomFactor = std::pow(1.5, event->angleDelta().y() / 120);
        doZoom(zoomFactor);
    }
}

bool ImageViewerWidget::onNativeZoomGestureEvent(QNativeGestureEvent *event)
{
    doZoom(std::pow(2, event->value()));
    return true;
}

void ImageViewerWidget::doZoom(float zoomFactor)
{
    auto previousZoomLevel = m_imageInfo.zoomLevel;
    m_imageInfo.zoomLevel *= zoomFactor;

    m_imageInfo.zoomLevel = std::max(std::min(0, m_imageInfo.zoomLevel), 20);

    auto _zoomFactor = m_imageInfo.zoomLevel / previousZoomLevel;

    scale(_zoomFactor, _zoomFactor);
}

void ImageViewerWidget::doPanning(int x, int y)
{
    horizontalScrollBar()->setValue(horizontalScrollBar()->value() - x);
    verticalScrollBar()->setValue(verticalScrollBar()->value() - y);
}
