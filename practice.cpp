#include "practice.h"

Practice::Practice(QWidget *parent) :
    Level(parent)
{
    back.setMap(QPixmap(":/stuff/forestBig.png"));

    addWeakEnemy(QPoint(start.x() + 1000, start.y() + 60));
    addWeakEnemy(QPoint(start.x() + 1200, start.y() + 60));
    addStrongEnemy(QPoint(start.x() + 1400, start.y() - 160));
    addStrongEnemy(QPoint(start.x() + 1800, start.y() - 160));
    addStrongEnemy(QPoint(start.x() + 1900, start.y() - 260));
    addWeakEnemy(QPoint(start.x() + 1700, start.y() + 60));

    addWeakEnemy(QPoint(start.x() + 2500, start.y() + 60));
    addStrongEnemy(QPoint(start.x() + 2700, start.y() - 260));
    addStrongEnemy(QPoint(start.x() + 2700, start.y() - 160));
    addWeakEnemy(QPoint(start.x() + 2550, start.y() + 60));
    addWeakEnemy(QPoint(start.x() + 2600, start.y() + 60));
    addStrongEnemy(QPoint(start.x() + 2850, start.y() - 260));
    addStrongEnemy(QPoint(start.x() + 2850, start.y() - 160));
    addStrongEnemy(QPoint(start.x() + 2850, start.y() - 360));
}

void Practice::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_A || event->key() == Qt::Key_D) {
        moveBack(event);
    }
}

void Practice::moveBack(QKeyEvent *event)
{
    if (wise == nullptr) {
        return;
    }
    cameraHandle(540, 1097);
    wise->move(event);
    setBorders(15, 6345);
    repaint();
}
