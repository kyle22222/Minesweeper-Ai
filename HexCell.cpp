#include "HexCell.h"

HexCell::HexCell(int row, int col, int adjacent, int pixelSize, CellState state, QGraphicsItem* parent)
    : Cell{row, col, adjacent, pixelSize, state, parent} {
    buildPolygon();
}

QRectF HexCell::boundingRect() const {
    return polygon.boundingRect();
}

QPainterPath HexCell::shape() const {
    QPainterPath path;
    path.addPolygon(polygon);
    return path;
}

void HexCell::draw(QPainter* p) {
    p->drawPolygon(polygon);
}

QPointF HexCell::hexCenter() const {
    qreal cx = c * 0.75 * size;
    qreal cy = r * std::sqrt(3) * size / 2;

    if (c & 1) cy += std::sqrt(3) * size / 4;

    return QPointF(cx, cy);
}

void HexCell::buildPolygon() {
    polygon.clear();
    QPointF center = hexCenter();

    for (int i = 0; i < 6; ++i) {
        const qreal angle = qDegreesToRadians(60.0 * i - 30.0);
        const qreal x = center.x() - size / 2 * std::sin(angle);
        const qreal y = center.y() - size / 2 * std::cos(angle);
        polygon << QPointF(x, y);
    }
}
