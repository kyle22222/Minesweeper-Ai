#ifndef GAMECONFIGDOCK_H
#define GAMECONFIGDOCK_H

#include <QDockWidget>
#include "coreGameTypes.h"

QT_BEGIN_NAMESPACE
namespace Ui {
    class GameConfigDock;
}

QT_END_NAMESPACE

class GameConfigDock : public QDockWidget {
        Q_OBJECT
    public:
        GameConfigDock(QWidget* parent = nullptr);
        ~GameConfigDock();

    public slots:
        void initGame();
        void setMineMode(bool isPercent);
        void diffBoxChanged();

    signals:
        void gameCreated();
        void startButtonPressed(StdDifficulty diff = StdDifficulty::Intermediate,
                                CellShape shape = CellShape::Square);
        void startButtonPressed(int rows, int cols, int mines, CellShape shape = CellShape::Square);
        void simpleAgentBtnPressed();
        void patternAgentBtnPressed();

    private:
        Ui::GameConfigDock* ui;
};

#endif // GAMECONFIGDOCK_H
