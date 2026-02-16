#ifndef PATTERNAGENT_H
#define PATTERNAGENT_H

#include <QList>

class Player;

struct Move;

struct PMove {
    int row;
    int col;
    int action; // 0=Reveal, 1=Flag
};

class PatternAgent {
    public:
        static void run(Player* player);

    private:
        static QList<PMove> getMoves(const QList<QList<int >> & boardView);
};

#endif // PATTERNAGENT_H
