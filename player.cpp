#include "Player.h"
#include "Game.h"
#include "Cell.h"
#include "coreGameTypes.h"

using namespace std;

Player::Player(Game* game) : game(game) {
    if (!game) return;

    int rows = game->getRows();
    int cols = game->getCols();
    gameView.resize(rows);

    for (int i = 0; i < rows; ++i) {
        gameView[i].resize(cols);
        gameView[i].fill(10);
    }

    initView();
}

void Player::addToAverage(bool isSimple, qreal cellPercent) {
    qreal total = 0;

    if (isSimple) {
        simpleAgentPercentages.append(cellPercent);

        for (qreal percent : std::as_const(simpleAgentPercentages)) total += percent;

        qInfo() << "Simple Agent Current Average: " << total / simpleAgentPercentages.size() << "%";
    } else {
        patternAgentPercentages.append(cellPercent);

        for (qreal percent : std::as_const(patternAgentPercentages)) total += percent;

        qInfo() << "Pattern Agent Current Average: " << total / patternAgentPercentages.size() << "%";
    }
}

int Player::convertState(const Cell* cell) const {
    if (!cell) return 10;

    const CellState s = cell->getState();

    switch (s) {
        case CellState::Hidden:
            return 10;

        case CellState::Flagged:
            return 9;

        case CellState::Revealed:
            return cell->getAdj(); //0-8

        case CellState::Blown:
            return 11;

        default:
            return 10;
    }
}

void Player::initView() {
    if (!game) return;

    for (Cell* cell : game->getGraph().vertices()) {
        int r = cell->getR();
        int c = cell->getC();
        gameView[r][c] = convertState(cell);
    }
}

void Player::makeMove(int r, int c, int action) {
    if (!game) return;

    Cell* target = game->getCell(r, c);

    if (!target) return;

    CellState state = target->getState();

    // flag
    if (action == 1) {
        // Only right-click if it is currently HIDDEN.
        // If it's already Flagged/Revealed, do nothing
        if (state == CellState::Hidden)
            game->applyMove(target, Qt::RightButton);
    }
    // reveal
    else if (action == 0) {
        // Only left-click if it is HIDDEN.
        // If it's Flagged do nothing
        if (state == CellState::Hidden)
            game->applyMove(target, Qt::LeftButton);
    }
}

QList<qreal> Player::simpleAgentPercentages = {};
QList<qreal> Player::patternAgentPercentages = {};
