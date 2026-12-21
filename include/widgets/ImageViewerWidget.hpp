#pragma once

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QImage>
#include <QNativeGestureEvent>

#include <filesystem>

namespace fs = std::filesystem;


class ImageViewerWidget : public QGraphicsView
{
    Q_OBJECT

    public:
        ImageViewerWidget(const fs::path& imagePath, QWidget* parent = nullptr);

        fs::path getImagePath();
        void doZoom(float zoomFactor);
        void doPanning(int x, int y);

        bool event(QEvent* event) override;
        void wheelEvent(QWheelEvent* event) override;

    private:
        void loadImage();
        void handleWheelEvent(QWheelEvent* event);
        bool onNativeZoomGestureEvent(QNativeGestureEvent* event);

        QGraphicsScene* m_graphicsScene;
        QGraphicsPixmapItem* m_photo;
        QImage m_image;
        struct
        {
            fs::path imagePath = "";
            int imageWidth = 0;
            int imageHeight = 0;
            int zoomLevel = 0;
        } m_imageInfo;
};
