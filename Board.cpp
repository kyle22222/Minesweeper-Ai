#include "Board.h"
#include "Cell.h"
#include "HexCell.h"
#include "SquareCell.h"

Board::Board(StdDifficulty diff, CellShape shape, QObject* parent)
    : QGraphicsScene{parent}, shape(shape) {
    buildGrid(difficultyDB[diff].rows, difficultyDB[diff].cols);
    this->game = new Game(this->items(), shape, diff);
}

Board::Board(int rows, int cols, int mines, CellShape shape, QObject* parent)
    : QGraphicsScene{parent}, shape(shape) {
    buildGrid(rows, cols);
    this->game = new Game(this->items(), shape, rows, cols, mines);
}

void Board::setupDock(GameInfoDock* info) {
    connect(game, &Game::gameStarted, info, &GameInfoDock::startClock);
    connect(game, &Game::gameEnded, info, &GameInfoDock::stopClock);
    connect(game, &Game::flagsIncremented, info, &GameInfoDock::decrementMinesLeft);
    connect(game, &Game::flagsDecremented, info, &GameInfoDock::incrementMinesLeft);
    info->setMines(this->game->getMines());
}

void Board::mousePressEvent(QGraphicsSceneMouseEvent* e) {
    if (this->game->getState() == GameState::Lost || this->game->getState() == GameState::Won) {
        e->accept();
        return;
    }

    if (QGraphicsItem* it = itemAt(e->scenePos(), QTransform())) {
        if (auto* cell = qgraphicsitem_cast<Cell*>(it))
            this->game->applyMove(cell, e->button());
    }
}

void Board::mouseDoubleClickEvent(QGraphicsSceneMouseEvent* e) {
    this->mousePressEvent(e);
}

void Board::buildGrid(int rows, int cols) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            Cell* cell;

            if (shape == CellShape::Square) cell = new SquareCell(r, c);
            else cell = new HexCell(r, c);

            this->addItem(cell);
        }
    }
}
