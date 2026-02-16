#ifndef GAMEINFODOCK_H
#define GAMEINFODOCK_H

#include <QDockWidget>
#include <QLCDNumber>
#include <QTimer>
#include <QElapsedTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
    class GameInfoDock;
}

QT_END_NAMESPACE

class GameInfoDock : public QDockWidget {
        Q_OBJECT
    public:
        GameInfoDock(QWidget* parent = nullptr);
        ~GameInfoDock();

        int getTime() const;
        void setMines(int newMines);

    public slots:
        void resetClock();
        void startClock();
        void stopClock();
        void updateClockDisplay();
        void decrementMinesLeft();
        void incrementMinesLeft();

    private:
        Ui::GameInfoDock* ui;
        QTimer* timer;
        QElapsedTimer elapsedTimer;
};

#endif // GAMEINFODOCK_H
