#ifndef SCENE_H
#define SCENE_H

#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include "hpbar.h"

class Scene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit Scene();

    ~Scene() = default;

    void damageWise(int val);

signals:
    // Сигнал для передачи координат положения курсора мыши
    void signalTargetCoordinate(QPointF point);

public slots:
    void destroy(QGraphicsItem *item);

private:
    // Функция, в которой производится отслеживание положения мыши
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event);

private:
    HPBar* _hp;
};

#endif // SCENE_H
