#ifndef SIMPLEAGENT_H
#define SIMPLEAGENT_H

#include <QList>
#include <QPair>
#include <Player.h>

struct Move {
    int row;
    int col;
    int action;
};

class SimpleAgent {
    public:
        static void run(Player* player);
        static QList<Move> getMoves(const QList<QList<int >> & boardView);
};

#endif // SIMPLEAGENT_H
