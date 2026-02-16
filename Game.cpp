#include "Game.h"
#include <QRandomGenerator>

Game::Game(QList<QGraphicsItem*> cellItems, CellShape shape, int rows, int cols, int mines)
    : QObject{nullptr}, rows(rows), cols(cols), mines(mines) {
    buildGraph(cellItems, shape);
    this->state = GameState::Uninitiated;
}

Game::Game(QList<QGraphicsItem*> cellItems, CellShape shape, StdDifficulty diff) : QObject{nullptr} {
    this->rows = difficultyDB[diff].rows;
    this->cols = difficultyDB[diff].cols;
    this->mines = difficultyDB[diff].mines;
    buildGraph(cellItems, shape);
    this->state = GameState::Uninitiated;
}

void Game::applyMove(Cell* cell, Qt::MouseButton button) {
    if (this->state == GameState::Lost || this->state == GameState::Won) return;
    else if (this->state == GameState::Uninitiated) {
        this->state = GameState::Active;
        emit this->gameStarted();
    }

    using s = CellState;
    s oldState = cell->getState();
    s newState = cell->click(button);

    if (oldState == CellState::Hidden && newState == CellState::Revealed)
        unrevealedSafeCells--;

    if (oldState == s::Revealed && newState == s::Revealed && cell->getAdj() > 0) this->chord(cell);
    else if (oldState == newState) return;
    else if (newState == s::Revealed && cell->getAdj() == 0) this->revealEmptyCells(cell);
    else if (newState == s::Blown) this->loseGame(cell);
    else if (oldState != s::Flagged && newState == s::Flagged) emit this->flagsIncremented();
    else if (newState == s::Hidden) emit this->flagsDecremented();

    if (unrevealedSafeCells == 0) this->winGame();
}

GameState Game::getState() const {
    return state;
}

int Game::getRows() const {
    return rows;
}

int Game::getCols() const {
    return cols;
}

int Game::getMines() const {
    return mines;
}

Cell* Game::getCell(int r, int c) const {
    if (!inBounds(r, c)) return nullptr;

    return this->cellGrid[r][c];
}

Graph<Cell*> Game::getGraph() {
    return cellGraph;
}

void Game::revealStarterCell() {
    this->state = GameState::Active;
    applyMove(this->starterCell, Qt::LeftButton);
}

bool Game::inBounds(int r, int c) const {
    return r >= 0 && r < this->rows && c >= 0 && c < this->cols;
}

void Game::buildGraph(QList<QGraphicsItem*> cellItems, CellShape shape) {
    QList<int> evenDR;
    QList<int> oddDR;
    QList<int> DC;

    if (shape == CellShape::Square) {
        evenDR = {-1, -1, -1, 0, 0, 1, 1, 1};
        oddDR = evenDR;
        DC = {-1, 0, 1, -1, 1, -1, 0, 1};;
    } else {
        evenDR = {-1, 0, -1, 1, -1, 0};
        oddDR = {0, 1, -1, 1, 0, 1};
        DC = {-1, -1, 0, 0, 1, 1};
    }

    QList<Cell*> cells;
    this->cellGrid.resize(this->rows);

    for (int i = 0; i < this->rows; i++)
        this->cellGrid[i].resize(this->cols);

    for (auto* item : cellItems) {
        if (Cell* cell = qgraphicsitem_cast<Cell*>(item)) {
            this->cellGrid[cell->getR()][cell->getC()] = cell;
            cells.append(cell);
            cellGraph.addVertex(cell);
        }
    }

    for (int i = 0; i < cellGrid.length(); i++) {
        QList<Cell*> cellRow = this->cellGrid[i];

        for (Cell* v : cellRow) {
            if (!v) continue;

            for (int k = 0; k < DC.length(); k++) {
                int nc = v->getC() + DC[k];
                int nr = v->getR() + ((v->getC() % 2 == 0) ? evenDR[k] : oddDR[k]);

                if (Cell* u = getCell(nr, nc))
                    cellGraph.addUndirectedEdge(v, u);
            }
        }
    }

    placeMines(cells);
}

void Game::placeMines(QList<Cell*> cells) {
    const int n = this->rows * this->cols;
    QList<Cell*> mineCells;

    for (int i = n - 1; i >= n - this->mines; i--) {
        int t = QRandomGenerator::global()->bounded(i + 1);
        cells[t]->setMine(true);
        mineCells.append(cells[t]);
        cells.removeAt(t);
    }

    countAdjacentMines(mineCells);
    QList<Cell*> blankCells;
    unrevealedSafeCells = 0;

    for (Cell* cell : std::as_const(cells)) {
        if (!cell->isMine()) this->unrevealedSafeCells++;

        if (!cell->isMine() && cell->getAdj() == 0)
            blankCells.append(cell);
    }

    markStarterCell(blankCells);
}

void Game::countAdjacentMines(QList<Cell*> mineCells) {
    for (Cell* mine : mineCells) {
        for (Cell* adjCell : cellGraph.neighbours(mine))
            adjCell->incrementAdjacent();
    }
}

void Game::chord(Cell* cell) {
    int flagged = 0;

    for (Cell* neighbour : cellGraph.neighbours(cell)) {
        if (neighbour->getState() == CellState::Flagged) flagged++;
    }

    if (cell->getAdj() != flagged) return;

    for (Cell* neighbour : cellGraph.neighbours(cell)) {
        CellState oldState = neighbour->getState();
        CellState newState = neighbour->click(Qt::MouseButton::LeftButton);

        if (oldState == CellState::Hidden && newState == CellState::Revealed)
            unrevealedSafeCells--;

        if (newState == CellState::Revealed && neighbour->getAdj() == 0)
            this->revealEmptyCells(neighbour);

        if (newState == CellState::Blown) this->loseGame(neighbour);
    }
}

void Game::revealEmptyCells(Cell* cell) {
    cellGraph.bfs(cell,
    [&](Cell * c) {
        CellState oldState = c->getState();
        CellState newState = c->click(Qt::MouseButton::LeftButton);

        if (oldState == CellState::Hidden && newState == CellState::Revealed)
            unrevealedSafeCells--;
    },

    [&](Cell * c) {
        return c->getAdj() == 0;
    });
};

void Game::loseGame(Cell* cell) {
    // *INDENT-OFF*
    cellGraph.bfs(cell,
        [&](Cell * c) {if (c->isMine()) c->click(Qt::MouseButton::LeftButton);},
        [&](Cell*) {return true;}
    );
    // *INDENT-ON*
    this->state = GameState::Lost;
    emit this->gameEnded();
}

void Game::winGame() {
    this->state = GameState::Won;
    emit this->gameEnded();
};

void Game::markStarterCell(QList<Cell*> blankCells) {
    for (const auto& row : std::as_const(cellGrid)) {
        for (Cell* c : row) {
            if (c && c->getState() != CellState::Hidden) return;
        }
    }

    if (!blankCells.isEmpty()) {
        int i = QRandomGenerator::global()->bounded(blankCells.size());
        this->starterCell = blankCells[i];
        this->starterCell->setStarter();
    }
};
