#include "tempitem.h"

TempItem::TempItem(const int& id, Scene *scene, const int& lifespan) :
    Object{id, scene}
{
    awake(lifespan);
}

TempItem::TempItem(const int& id, const QPixmap &image, Scene *scene, const int& lifespan) :
    Object{id, image, scene}
{
    awake(lifespan);
}


void TempItem::awake(const int &lifespan)
{
    liveTimer = new QTimer(this);

    connect(liveTimer, &QTimer::timeout, this, &TempItem::die);

    liveTimer->start(lifespan);
}

void TempItem::die()
{
    Object::destroy();
    deleteLater();
}
