#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "Board.h"
#include "Player.h"
#include "SimpleAgent.h"
#include "PatternAgent.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    this->info = new GameInfoDock(this);
    this->config = new GameConfigDock(this);
    this->addDockWidget(Qt::LeftDockWidgetArea, this->config);
    splitDockWidget(config, info, Qt::Vertical);
    this->showMaximized();
    connect(this->config, qOverload<StdDifficulty, CellShape>(&GameConfigDock::startButtonPressed),
            this, qOverload<StdDifficulty, CellShape>(&MainWindow::newGameSetup));
    connect(this->config, qOverload<int, int, int, CellShape>(&GameConfigDock::startButtonPressed),
            this, qOverload<int, int, int, CellShape>(&MainWindow::newGameSetup));
    connect(this->config, &GameConfigDock::simpleAgentBtnPressed,
            this, &MainWindow::runSimpleAgent);
    connect(this->config, &GameConfigDock::patternAgentBtnPressed,
            this, &MainWindow::runPatternAgent);
    connect(this->config, &GameConfigDock::gameCreated, this->info, &GameInfoDock::resetClock);
    newGameSetup();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::newGameSetup(StdDifficulty diff, CellShape shape) {
    Board* board = new Board(diff, shape, this);
    board->setupDock(this->info);
    ui->graphicsView->setScene(board);
    ui->graphicsView->fitInView(board->sceneRect(), Qt::KeepAspectRatio);
}

void MainWindow::newGameSetup(int rows, int cols, int mines, CellShape shape) {
    Board* board = new Board(rows, cols, mines, shape, this);
    board->setupDock(this->info);
    ui->graphicsView->setScene(board);
    ui->graphicsView->fitInView(board->sceneRect(), Qt::KeepAspectRatio);
}

void MainWindow::runSimpleAgent() {
    Board* board = qobject_cast<Board*>(ui->graphicsView->scene());

    if (!board) {
        qDebug() << "No board active!";
        return;
    }

    Game* game = board->getGame();

    if (!game) {
        qDebug() << "No game active!";
        return;
    }

    game->revealStarterCell();
    Player player(game);
    SimpleAgent::run(&player);
}

void MainWindow::runPatternAgent() {
    Board* board = qobject_cast<Board*>(ui->graphicsView->scene());

    if (!board) {
        qDebug() << "No board active!";
        return;
    }

    Game* game = board->getGame();

    if (!game) {
        qDebug() << "No game active!";
        return;
    }

    game->revealStarterCell();
    Player player(game);
    PatternAgent::run(&player);
}
