#include "CustomView.h"

CustomView::CustomView(QWidget* parent) : QGraphicsView(parent) {
    this->setDragMode(QGraphicsView::NoDrag);
    this->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    this->setResizeAnchor(QGraphicsView::AnchorUnderMouse);
}

void CustomView::mousePressEvent(QMouseEvent* event) {
    if (event->button() != Qt::MiddleButton) {
        QGraphicsView::mousePressEvent(event);
        return;
    }

    this->panning = true;
    this->lastPanPoint = event->pos();
    setCursor(Qt::ClosedHandCursor);
    event->accept();
}

void CustomView::mouseMoveEvent(QMouseEvent* event) {
    if (!panning) return;

    QPointF delta = event->pos() - this->lastPanPoint;
    horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
    verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
    this->lastPanPoint = event->pos();
    event->accept();
}

void CustomView::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() != Qt::MiddleButton) {
        QGraphicsView::mouseReleaseEvent(event);
        return;
    }

    this->panning = false;
    unsetCursor();
    event->accept();
}

void CustomView::wheelEvent(QWheelEvent* event) {
    qreal scaleFactor;
    QPointF scenePosBefore = mapToScene(event->position().toPoint());
    QPointF viewPosBefore = event->position();

    if (event->angleDelta().y() > 0)
        scaleFactor = 1.1;
    else if (event->angleDelta().y() < 0)
        scaleFactor = 1 / 1.1;
    else {
        event->ignore();
        return;
    }

    QTransform t = transform();
    qreal currentScale = t.m11();
    qreal newScale = currentScale * scaleFactor;

    if (newScale < this->minScale)
        scaleFactor = this->minScale / currentScale;
    else if (newScale > this->maxScale)
        scaleFactor = this->maxScale / currentScale;

    setTransformationAnchor(QGraphicsView::NoAnchor);
    scale(scaleFactor, scaleFactor);
    QPointF viewPosAfter = mapFromScene(scenePosBefore);
    QPointF delta = viewPosAfter - viewPosBefore;
    horizontalScrollBar()->setValue(horizontalScrollBar()->value() + int(delta.x()));
    verticalScrollBar()->setValue(verticalScrollBar()->value() + int(delta.y()));
    event->accept();
}
