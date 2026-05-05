#ifndef OBJECT_H
#define OBJECT_H

#include <QGraphicsItem>
#include <QObject>
#include <QGraphicsPixmapItem>
#include "scene.h"

class Object : public QObject, public QGraphicsItem
{
    Q_OBJECT

signals:
    void destroy_signal(Object *obj);

public:

    explicit Object(const int& id, Scene* scene, QGraphicsItem* parent = nullptr);
    Object(const int& id, const QPixmap& pixmap, Scene *scene, QGraphicsItem* parent = nullptr);

    ~Object() = default;

    const int& id() const;

    void setPixmap(const QPixmap &px);
    QGraphicsPixmapItem* sprite() const;

    void destroy();

    // QGraphicsItem
    QRectF boundingRect() const override;                 // = объединение детей
    QPainterPath shape() const override;                  // = shape спрайта, преобразованный к this
    void paint(QPainter*, const QStyleOptionGraphicsItem*, QWidget*) override {} // ничего не рисуем

protected:
    void initSprite(const QPixmap& sprite);

protected:
    Scene *_scene;
    int _id;
    QGraphicsPixmapItem* _sprite = nullptr;
};

#endif // OBJECT_H
