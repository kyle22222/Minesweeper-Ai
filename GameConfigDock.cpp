#include "GameConfigDock.h"
#include "ui_GameConfigDock.h"

GameConfigDock::GameConfigDock(QWidget* parent)
    : QDockWidget{parent}, ui(new Ui::GameConfigDock) {
    ui->setupUi(this);
    connect(ui->simpleAgentButton, &QPushButton::clicked, this, &GameConfigDock::simpleAgentBtnPressed);
    connect(ui->patternAgentButton, &QPushButton::clicked, this, &GameConfigDock::patternAgentBtnPressed);
    connect(ui->difficultyBox, &QComboBox::currentIndexChanged, this, &GameConfigDock::diffBoxChanged);
}

GameConfigDock::~GameConfigDock() {
    delete ui;
}

void GameConfigDock::initGame() {
    CellShape shape = (this->ui->shapeBox->currentText() == "Square") ? CellShape::Square : CellShape::Hexagonal;
    QString diffTxt = this->ui->difficultyBox->currentText();
    StdDifficulty diff;
    emit gameCreated();

    if (diffTxt == "Beginner") diff = StdDifficulty::Beginner;
    else if (diffTxt == "Intermediate") diff = StdDifficulty::Intermediate;
    else if (diffTxt == "Expert") diff = StdDifficulty::Expert;
    else {
        int r = this->ui->rowBox->value();
        int c = this->ui->columnBox->value();
        int m;

        if (!this->ui->mineCheckBox->isChecked()) m = this->ui->mineBox->value();
        else
            m = qRound(r * c * this->ui->mineBox->value() / 100);

        emit startButtonPressed(r, c, m, shape);
        return;
    }

    emit startButtonPressed(diff, shape);
}

void GameConfigDock::setMineMode(bool isPercent) {
    QDoubleSpinBox* m = this->ui->mineBox;

    if (isPercent) {
        m->setDecimals(2);
        m->setRange(0, 100);
        m->setValue(20);
        m->setSuffix("%");
        m->setSingleStep(0.1);
    } else {
        m->setDecimals(0);
        m->setRange(0, 1000000);
        m->setValue(40);
        m->setSuffix("");
        m->setSingleStep(1);
    }
}

void GameConfigDock::diffBoxChanged() {
    const QString& diffStr = ui->difficultyBox->currentText();
    StdDifficulty diff;

    if (diffStr == "Beginner") diff = StdDifficulty::Beginner;
    else if (diffStr == "Intermediate") diff = StdDifficulty::Intermediate;
    else if (diffStr == "Expert") diff = StdDifficulty::Expert;

    ui->columnBox->setValue(difficultyDB[diff].cols);
    ui->rowBox->setValue(difficultyDB[diff].rows);
    ui->mineBox->setValue(difficultyDB[diff].mines);
    ui->mineCheckBox->setCheckState(Qt::Unchecked);
}
