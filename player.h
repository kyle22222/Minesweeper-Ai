#ifndef PLAYER_H
#define PLAYER_H

#include <QList>

class Game;
class Cell;

class Player {
    public:
        Player(Game* game);

        static constexpr int FLAGGED = 9;   //temp 0-8=numbered tiles
        static constexpr int UNREVEALED = 10;  //temp
        static void addToAverage(bool isSimple, qreal cellPercent);

        void initView(); // more like updateView()
        void makeMove(int x, int y, int action);  //if flag update view and continue do nothing
        Game* getGame() const {
            return game;
        }

        const QList<QList<int>>& getGameView() const {
            return gameView;
        }
        bool isGameActive() const;

    private:
        Game* game;
        QList<QList<int>> gameView;
        static QList<qreal> simpleAgentPercentages;
        static QList<qreal> patternAgentPercentages;

        int convertState(const Cell* cell) const;

};

#endif // PLAYER_H
