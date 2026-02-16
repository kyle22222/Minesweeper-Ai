#ifndef GAME_H
#define GAME_H

#include <QObject>
#include "Cell.h"
#include "Graph.h"
#include "coreGameTypes.h"

class Game : public QObject {
        Q_OBJECT
    public:
        Game(QList<QGraphicsItem*> cellItems, CellShape shape = CellShape::Square, int rows = 9, int cols = 9, int mines = 10);
        Game(QList<QGraphicsItem*> cellItems, CellShape shape = CellShape::Square, StdDifficulty diff = StdDifficulty::Beginner);

        void applyMove(Cell* cell, Qt::MouseButton button);

        GameState getState() const;
        int getRows() const;
        int getCols() const;
        int getMines() const;
        Cell* getCell(int r, int c) const;
        Graph<Cell*> getGraph();

        void revealStarterCell();
        bool inBounds(int r, int c) const;

    signals:
        void gameStarted();
        void gameEnded();
        void flagsIncremented();
        void flagsDecremented();

    private:
        int rows, cols, mines;
        Graph<Cell*> cellGraph;
        GameState state;
        int cellsFlagged = 0;
        QList<QList<Cell*>> cellGrid;
        Cell* starterCell;
        int unrevealedSafeCells;

        void buildGraph(QList<QGraphicsItem*> cellItems, CellShape shape);
        void placeMines(QList<Cell*> cellItems);
        void countAdjacentMines(QList<Cell*> mineCells);
        void chord(Cell* cell);
        void revealEmptyCells(Cell* cell);
        void loseGame(Cell* cell);
        void winGame();
        void markStarterCell(QList<Cell*> blankCells);
};

#endif // GAME_H
