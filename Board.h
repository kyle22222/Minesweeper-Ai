/**
 * This class represents the visual interface and functionality of the minesweeper game.
 * It is the actual graphical scene of the graphics view.
 * This handles the mouse events whereas the "game" member variable handles the game logic.
 */

#ifndef BOARD_H
#define BOARD_H

#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include "Game.h"
#include "GameInfoDock.h"
#include "coreGameTypes.h"

class Board : public QGraphicsScene {
        Q_OBJECT
    public:
        Board(StdDifficulty diff = StdDifficulty::Beginner,
              CellShape shape = CellShape::Square, QObject* parent = nullptr);
        explicit Board(int rows, int cols, int mines,
                       CellShape shape = CellShape::Square, QObject* parent = nullptr);

        void setupDock(GameInfoDock* info);
        Game* getGame() const {
            return this->game;
        };

    protected:
        void mousePressEvent(QGraphicsSceneMouseEvent* e) override;
        void mouseDoubleClickEvent(QGraphicsSceneMouseEvent* e) override;

    private:
        Game* game;
        CellShape shape;

        void buildGrid(int rows, int cols);
};

#endif // BOARD_H
