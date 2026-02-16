#ifndef COREGAMETYPES_H
#define COREGAMETYPES_H

#include <QPoint>
#include <QHash>

enum class CellState : quint8 {Hidden, Revealed, Flagged, Blown};
enum class GameState : quint8 {Won, Lost, Active, Uninitiated};
enum class StdDifficulty {Beginner, Intermediate, Expert};
enum class CellShape {Square, Hexagonal};

struct DifficultyData {
    int rows, cols, mines;
};

static const QHash<StdDifficulty, DifficultyData> difficultyDB = {
    {StdDifficulty::Beginner, {9, 9, 10}},
    {StdDifficulty::Intermediate, {16, 16, 40}},
    {StdDifficulty::Expert, {16, 30, 99}}
};

#endif // COREGAMETYPES_H
