#include "training.h"
#include "ui_training.h"

Training::Training(QWidget *parent) :
    Level(parent)
{
    back.setMap(QPixmap(":/stuff/forestSmall.png"));
    back.setPosition(QPoint(back.position().x() - 400, back.position().y()));

    addWeakEnemy(QPoint(start.x() + 4900, start.y() + 60));
    //addStrongEnemy(QPoint(start.x() + 2600, start.y() - 160));
}
