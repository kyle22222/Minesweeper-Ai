#ifndef SQUARECELL_H
#define SQUARECELL_H

#include <QGraphicsRectItem>
#include "Cell.h"

class SquareCell : public Cell {
    public:
        SquareCell(int row, int col, int adjacent = 0, int pixelSize = 40,
                   CellState state = CellState::Hidden, QGraphicsItem* parent = nullptr);

        QRectF boundingRect() const override;
        QPainterPath shape() const override;

    protected:
        void draw(QPainter* p) override;
};

#endif // SQUARECELL_H
