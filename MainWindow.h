#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "GameConfigDock.h"
#include "GameInfoDock.h"
#include "coreGameTypes.h"

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}

QT_END_NAMESPACE

class MainWindow : public QMainWindow {
        Q_OBJECT
    public:
        MainWindow(QWidget* parent = nullptr);
        ~MainWindow();

    private:
        Ui::MainWindow* ui;
        GameConfigDock* config;
        GameInfoDock* info;

    private slots:
        void newGameSetup(StdDifficulty diff = StdDifficulty::Intermediate,
                          CellShape shape = CellShape::Square);
        void newGameSetup(int rows, int cols, int mines, CellShape shape = CellShape::Square);
        void runSimpleAgent();
        void runPatternAgent();
};

#endif // MAINWINDOW_H
