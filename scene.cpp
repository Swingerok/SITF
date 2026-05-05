#include "scene.h"

Scene::Scene()
{
    _hp = new HPBar(100);
    addItem(_hp);
    _hp->setPos(10, 10); // левый верхний угол
}

void Scene::destroy(QGraphicsItem *item)
{
    removeItem(item);
}

void Scene::damageWise(int val)
{
    while (val > 0) {
        _hp->damage(val);
        val--;
    }
}


void Scene::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    emit signalTargetCoordinate(event->scenePos());
}
