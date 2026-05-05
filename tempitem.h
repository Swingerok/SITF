#ifndef TEMPITEM_H
#define TEMPITEM_H

#include "object.h"
#include <QTimer>

class TempItem : public Object
{
    Q_OBJECT
public:
    TempItem(const int& id, const QPixmap& image, Scene* scene, const int& lifespan);
    TempItem(const int& id, Scene *scene, const int& lifespan);
    ~TempItem() = default;

private:
    void awake(const int& lifespan);

private slots:
    void die();

private:
    QTimer* liveTimer;          //таймер, по истечению которого объект уничтожается
};

#endif // TEMPITEM_H
