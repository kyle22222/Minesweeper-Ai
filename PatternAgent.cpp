#include "PatternAgent.h"
#include <QCoreApplication>
#include <QDebug>
#include <QPoint>
#include "Game.h"
#include "Player.h"

struct Constraint {
    QPoint center;
    int effectiveVal; // The number on the tile minus neighbouring flags
    QList<QPoint> neighbors;
};

// find all hidden neighbors for a specific cell
static QList<QPoint> getHiddenNeighbors(const QList<QList<int >> & board, int r, int c) {
    QList<QPoint> hidden;
    int rows = board.size();
    int cols = board[0].size();

    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;

            int nr = r + dr;
            int nc = c + dc;

            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                if (board[nr][nc] == 10)   // 10 = Hidden
                    hidden.append(QPoint(nr, nc));
            }
        }
    }

    return hidden;
}

// count flags around a cell
static int countFlags(const QList<QList<int>>& board, int r, int c) {
    int flags = 0;
    int rows = board.size();
    int cols = board[0].size();
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = r + dr;
            int nc = c + dc;
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                if (board[nr][nc] == 9) flags++; // 9 = Flagged
            }
        }
    }

    return flags;
}

// check if ALL hidden neighbours of cell a A is are also hidden neighbours of a cell B
static bool isSubset(const QList<QPoint>& A, const QList<QPoint>& B) {
    for (const QPoint& pA : A) {
        bool found = false;

        for (const QPoint& pB : B) {
            if (pA == pB) { // if neighbour of cell A is also neighbour of cell B
                found = true;
                break;
            }
        }

        if (!found) return false; // no neighbour of B is in A
    }

    return true; // return true if all hidden neighbours of A is also hidden neighbours of B
}

// subtract set A from set B
static QList<QPoint> subtract(const QList<QPoint>& B, const QList<QPoint>& A) {
    QList<QPoint> result;

    for (const QPoint& pB : B) {
        bool inA = false;

        for (const QPoint& pA : A) {
            if (pA == pB) { // if neighbour of cell A is also neighbour of cell B
                inA = true;
                break;
            }
        }

        if (!inA) result.append(pB); // if no cell of A is in B append B
    }

    return result;
}

void PatternAgent::run(Player* player) {
    if (!player) return;

    bool gameRunning = true;
    int moveLoops = 0;

    while (gameRunning) {
        player->initView();
        const auto& view = player->getGameView();
        QList<PMove> moves = getMoves(view);

        if (moves.isEmpty()) {
            qreal hiddenCellCount = 0;
            qreal totalCells = player->getGame()->getCols() * player->getGame()->getRows();

            for (int r = 0; r < player->getGameView().length(); r++) {
                for (int c = 0; c < player->getGameView()[0].length(); c++) {
                    if (player->getGameView()[r][c] == 10) hiddenCellCount++;
                }
            }

            qreal deducedCellPercentage = (totalCells - hiddenCellCount) / totalCells * 100;
            qInfo() << "Pattern Agent: " << deducedCellPercentage << "% of the cells are deduced";

            if (moveLoops > 0) player->addToAverage(false, deducedCellPercentage);

            break;
        }

        for (const PMove& m : std::as_const(moves))
            player->makeMove(m.row, m.col, m.action);

        QCoreApplication::processEvents();
        moveLoops++;
    }
}

QList<PMove> PatternAgent::getMoves(const QList<QList<int >> & board) {
    QList<PMove> moves;

    if (board.isEmpty()) return moves;

    int rows = board.size();
    int cols = board[0].size();
    QList<Constraint> constraints;

    // scan board and build constraints
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int val = board[r][c]; // number of tile

            // if numbered tile 1-8
            if (val > 0 && val < 9) {
                int flags = countFlags(board, r, c);
                QList<QPoint> hidden = getHiddenNeighbors(board, r, c);
                int effectiveVal = val - flags; // number of unflagged mines

                if (!hidden.isEmpty()) { // if a tile still have hidden neighbours create constraints
                    constraints.append({QPoint(r, c), effectiveVal, hidden});
                }
            }
        }
    }

    // compare all constraints
    for (int i = 0; i < constraints.size(); ++i) {
        for (int j = 0; j < constraints.size(); ++j) {
            if (i == j) continue;

            const Constraint& A = constraints[i];
            const Constraint& B = constraints[j];

            // only compare if they are close/sharing neighbors
            if (abs(A.center.x() - B.center.x()) > 2 ||
                    abs(A.center.y() - B.center.y()) > 2) continue;

            // is all hidden neighbors of A are also neighbors of B
            if (isSubset(A.neighbors, B.neighbors)) {
                // calculate difference
                int valDiff = B.effectiveVal - A.effectiveVal; // additional mines needed for B
                QList<QPoint> diffSet = subtract(B.neighbors, A.neighbors); // cells that are only neighbours of B and not A

                if (diffSet.isEmpty()) continue;

                // Pattern 1-1: If B has more neighbors than A but B doesn't need any more mines
                // then the extra neighbors in B must be safe
                if (valDiff == 0) {
                    for (const QPoint& p : std::as_const(diffSet)) {
                        moves.append({p.x(), p.y(), 0}); // 0 = Reveal
                    }
                }

                // Pattern 1-2: If the number of extra mines B needs is exactly the number of hidden neighbours of B
                // then all those extra neighbors must be MINES.
                if (valDiff == diffSet.size()) {
                    for (const QPoint& p : std::as_const(diffSet)) {
                        moves.append({p.x(), p.y(), 1}); // 1 = Flag
                    }
                }
            }
        }
    }

    return moves;
}
