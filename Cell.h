#ifndef CELL_H
#define CELL_H

#include <QGraphicsItem>
#include <QPainter>
#include "coreGameTypes.h"

class Cell : public QGraphicsItem {
    public:
        Cell(int row, int col, int adjacent = 0, int pixelSize = 40,
             CellState state = CellState::Hidden, QGraphicsItem* parent = nullptr);

        int getR() const;
        int getC() const;

        int getSize() const;
        void setSize(int newSize);

        int getAdj() const;
        void incrementAdjacent();

        bool isMine() const;
        void setMine(bool newIsMine);

        CellState getState() const;
        CellState click(Qt::MouseButton button);

        QRectF boundingRect() const override = 0;
        QPainterPath shape() const override = 0;

        void setStarter();

    protected:
        int r, c, adj, size;

        void paint(QPainter* p, const QStyleOptionGraphicsItem* opt, QWidget* w) override;
        virtual void draw(QPainter* p) = 0;

    private:
        bool isStarter {false};
        bool mine {false};
        CellState state;

        static QColor numberColor(int n);
};

#endif // CELL_H
