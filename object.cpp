#include "object.h"
#include <QDebug>

Object::Object(const int& id, Scene *scene, QGraphicsItem* parent) :
    QObject(), QGraphicsItem(parent), _id(id), _scene(scene)
{
    setFlag(QGraphicsItem::ItemHasNoContents, true); // рисует только дочерний спрайт
    setTransformOriginPoint(0, 0);                   // центр объекта = (0,0)
    connect(this, &Object::destroy_signal, _scene, &Scene::destroy);
}

Object::Object(const int& id, const QPixmap& pixmap, Scene *scene, QGraphicsItem* parent) :
    QObject(), QGraphicsItem(parent), _id(id), _scene(scene)
{
    setFlag(QGraphicsItem::ItemHasNoContents, true); // рисует только дочерний спрайт
    setTransformOriginPoint(0, 0);                   // центр объекта = (0,0)
    connect(this, &Object::destroy_signal, _scene, &Scene::destroy);
    initSprite(pixmap);
}

// object.cpp
void Object::initSprite(const QPixmap &px)
{
    if (_sprite) {
        // меняем геометрию существующего спрайта
        prepareGeometryChange();
        _sprite->setPixmap(px);
        _sprite->setOffset(-px.width()/2.0, -px.height()/2.0);
    } else {
        _sprite = new QGraphicsPixmapItem(this);
        _sprite->setPixmap(px);
        _sprite->setOffset(-px.width()/2.0, -px.height()/2.0);
        _sprite->setShapeMode(QGraphicsPixmapItem::HeuristicMaskShape);
        _sprite->setCacheMode(QGraphicsItem::DeviceCoordinateCache);
        _sprite->setZValue(0);
        // впервые геометрия появляется — prepareGeometryChange() не нужен
    }
    update();
}


void Object::destroy()
{
    emit destroy_signal(this);
    delete this;
}


const int &Object::id() const
{
    return _id;
}


void Object::setPixmap(const QPixmap& px)
{
      initSprite(px);
}

QRectF Object::boundingRect() const
{
    if (_sprite)
        return childrenBoundingRect(); // или _sprite->mapRectToParent(_sprite->boundingRect())
    return QRectF(-16, -16, 32, 32);   // запасной габарит до появления спрайта
}

QPainterPath Object::shape() const
{
    QPainterPath path;
    if (_sprite) {
        // Преобразуем shape спрайта из его локальных координат в локальные координаты this
        path.addPath(mapFromItem(_sprite, _sprite->shape()));
        return path;
    }
    path.addRect(boundingRect());
    return path;
}
