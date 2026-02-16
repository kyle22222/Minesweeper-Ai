#include "GameInfoDock.h"
#include "ui_GameInfoDock.h"
#include <QTime>

GameInfoDock::GameInfoDock(QWidget *parent)
    : QDockWidget{parent}, ui(new Ui::GameInfoDock) {
    ui->setupUi(this);
    this->timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &GameInfoDock::updateClockDisplay);
}

GameInfoDock::~GameInfoDock() {
    delete ui;
}

int GameInfoDock::getTime() const {
    return this->ui->mineLCD->value();
}

void GameInfoDock::setMines(int newMines) {
    this->ui->mineLCD->display(newMines);
}

void GameInfoDock::resetClock() {
    this->stopClock();
    this->ui->timerLCD->display(0);
}

void GameInfoDock::startClock() {
    elapsedTimer.restart();
    timer->start(1000);
}

void GameInfoDock::stopClock() {
    timer->stop();
}

void GameInfoDock::updateClockDisplay() {
    qint64 ms = elapsedTimer.elapsed();
    QTime time(0, 0, 0);
    time = time.addMSecs(ms);
    this->ui->timerLCD->display(time.toString("ss"));
}

void GameInfoDock::decrementMinesLeft() {
    this->ui->mineLCD->display(this->ui->mineLCD->value() - 1);
}

void GameInfoDock::incrementMinesLeft() {
    this->ui->mineLCD->display(this->ui->mineLCD->value() + 1);
}
