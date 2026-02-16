#ifndef HEXCELL_H
#define HEXCELL_H

#include "Cell.h"

class HexCell : public Cell {
    public:
        HexCell(int row, int col, int adjacent = 0, int pixelSize = 40,
                CellState state = CellState::Hidden, QGraphicsItem* parent = nullptr);

        QRectF boundingRect() const override;
        QPainterPath shape() const override;

    protected:
        void draw(QPainter* p) override;

    private:
        QPolygonF polygon;
        qreal hexWidth;
        qreal hexHeight;
        qreal horizSpacing;
        qreal vertSpacing;

        QPointF hexCenter() const;
        void buildPolygon();
};

#endif // HEXCELL_H
