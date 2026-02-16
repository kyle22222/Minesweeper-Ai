#include "Cell.h"
#include <QElapsedTimer>

Cell::Cell(int row, int col, int adjacent, int pixelSize, CellState state, QGraphicsItem* parent)
    : QGraphicsItem{parent}, r(row), c(col), adj(adjacent), size(pixelSize), state(state) {
    setFlag(QGraphicsItem::ItemIsSelectable, false);
    setAcceptedMouseButtons(Qt::LeftButton | Qt::RightButton);
}

int Cell::getR() const {
    return r;
}

int Cell::getC() const {
    return c;
}

int Cell::getSize() const {
    return size;
}

void Cell::setSize(int newSize) {
    size = newSize;
}

int Cell::getAdj() const {
    return adj;
}

void Cell::incrementAdjacent() {
    if (!this->isMine()) this->adj++;
}

bool Cell::isMine() const {
    return mine;
}

void Cell::setMine(bool newIsMine) {
    mine = newIsMine;
}

CellState Cell::getState() const {
    return state;
}

CellState Cell::click(Qt::MouseButton button) {
    if (button == Qt::MouseButton::LeftButton && this->state == CellState::Hidden && this->isMine())
        this->state = CellState::Blown;
    else if (button == Qt::MouseButton::RightButton && this->state == CellState::Hidden)
        this->state = CellState::Flagged;
    else if (button == Qt::MouseButton::RightButton && this->state == CellState::Flagged)
        this->state = CellState::Hidden;
    else if (button == Qt::MouseButton::LeftButton && this->state == CellState::Hidden)
        this->state = CellState::Revealed;
    else return this->state;

    this->update();
    return this->state;
}

void Cell::setStarter() {
    this->isStarter = true;
}

void Cell::paint(QPainter* p, const QStyleOptionGraphicsItem*, QWidget*) {
    p->setBrush(this->state == CellState::Revealed ? QColor(52, 52, 52) : QColor(96, 96, 96));
    QFont font = p->font();
    font.setBold(true);
    font.setPointSizeF(boundingRect().height() / 2);
    p->setFont(font);
    QPen pen = QPen(Qt::black);
    pen.setWidth(0);
    p->setPen(pen);
    draw(p);

    if (this->isStarter && this->state != CellState::Revealed) {
        pen.setColor(Qt::green);
        p->setPen(pen);
        p->drawText(boundingRect(), Qt::AlignCenter, "X");
    } else if (this->state == CellState::Flagged) {
        pen.setColor(Qt::red);
        p->setPen(pen);
        p->drawText(boundingRect(), Qt::AlignCenter, "⚑");
    } else if (this->state == CellState::Revealed && this->adj > 0) {
        pen.setColor(numberColor(this->adj));
        p->setPen(pen);
        p->drawText(boundingRect(), Qt::AlignCenter, QString::number(this->adj));
    } else if (this->state == CellState::Blown)
        p->drawText(boundingRect(), Qt::AlignCenter, "💣");
}

QColor Cell::numberColor(int n) {
    switch (n) {
        case 1: return QColor(25, 94, 207); // blue

        case 2: return QColor(28, 129, 34); // green

        case 3: return QColor(201, 39, 28); // red

        case 4: return QColor(17, 34, 120); // dark blue

        case 5: return QColor(120, 28, 17); // dark red

        case 6: return QColor(17, 120, 120); // teal

        case 7: return QColor(0, 0, 0); // black

        case 8: return QColor(128, 128, 128); // gray

        default: return Qt::transparent;
    }
}
