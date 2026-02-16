#include "SimpleAgent.h"
#include <QCoreApplication> // Optional: For processing UI events so it doesn't freeze
#include "Game.h"
#include "Player.h"
#include "qdebug.h"

void SimpleAgent::run(Player* player) {
    if (!player) return;

    bool gameRunning = true;
    int moveLoops = 0;

    // THE GAME LOOP
    while (gameRunning) {
        player->initView();
        const auto& view = player->getGameView();
        QList<Move> moves = getMoves(view);

        // Termination Check
        if (moves.isEmpty()) {
            qreal hiddenCellCount = 0;
            qreal totalCells = player->getGame()->getCols() * player->getGame()->getRows();

            for (int r = 0; r < player->getGameView().length(); r++) {
                for (int c = 0; c < player->getGameView()[0].length(); c++) {
                    if (player->getGameView()[r][c] == 10) hiddenCellCount++;
                }
            }

            qreal deducedCellPercentage = (totalCells - hiddenCellCount) / totalCells * 100;
            qInfo() << "Simple Agent: " << deducedCellPercentage << "% of the cells are deduced";

            if (moveLoops > 0) player->addToAverage(true, deducedCellPercentage);

            break;
        }

        // 4. Action
        for (const Move& m : std::as_const(moves))
            player->makeMove(m.row, m.col, m.action);

        // update ui
        QCoreApplication::processEvents();
        moveLoops++;
    }
}

QList<Move> SimpleAgent::getMoves(const QList<QList<int >> & board) {
    QList<Move> moves;

    if (board.isEmpty()) return moves;

    int rows = board.size();
    int cols = board[0].size();

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int val = board[r][c];

            // Only analyze revealed numbered cells (1-8)
            if (val <= 0 || val >= 9) continue;

            int flags = 0;
            int hidden = 0;
            QList<QPair<int, int>> hiddenNeighbors;

            // check neighbors
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr == 0 && dc == 0) continue;
                    int nr = r + dr;
                    int nc = c + dc;
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                        int nVal = board[nr][nc];

                        if (nVal == 9) flags++;
                        else if (nVal == 10) {
                            hidden++;
                            hiddenNeighbors.push_back({nr, nc});
                        }
                    }
                }
            }

            if (hidden == 0) continue;

            // Reveal
            if (flags == val) {
                for (auto p : hiddenNeighbors) {
                    moves.append({p.first, p.second, 0});
                }
            }
            // Flag
            else if (flags + hidden == val) {
                for (auto p : hiddenNeighbors) {
                    moves.append({p.first, p.second, 1});
                }
            }
        }
    }

    return moves;
}
