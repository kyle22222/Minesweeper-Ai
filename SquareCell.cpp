#include "SquareCell.h"

SquareCell::SquareCell(int row, int col, int adjacent, int pixelSize, CellState state, QGraphicsItem* parent)
    : Cell{row, col, adjacent, pixelSize, state, parent} {}

QRectF SquareCell::boundingRect() const {
    return QRectF(c * size, r * size, size, size);
}

QPainterPath SquareCell::shape() const {
    QPainterPath path;
    path.addRect(boundingRect());
    return path;
}

void SquareCell::draw(QPainter* p) {
    p->drawRect(boundingRect());
}
