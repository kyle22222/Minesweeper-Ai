#ifndef CUSTOMVIEW_H
#define CUSTOMVIEW_H

#include <QGraphicsView>
#include <QWheelEvent>
#include <QScrollBar>

class CustomView : public QGraphicsView {
        Q_OBJECT
    public:
        CustomView(QWidget* parent = nullptr);

    protected:
        void mousePressEvent(QMouseEvent* event) override;
        void mouseMoveEvent(QMouseEvent* event) override;
        void mouseReleaseEvent(QMouseEvent* event) override;
        virtual void wheelEvent(QWheelEvent* event) override;
        using QGraphicsView::QGraphicsView;

    private:
        bool panning{false};
        QPoint lastPanPoint;
        qreal minScale = 0.05;
        qreal maxScale = 8;
};

#endif // CUSTOMVIEW_H
