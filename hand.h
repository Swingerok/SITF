#ifndef HAND_H
#define HAND_H

#include "object.h"
#include <QTimer>
#include <math.h>
#include <QPainter>
#include "diflector.h"

class Hand : public Object
{
    Q_OBJECT
public:
    explicit Hand(Scene *scene);
    ~Hand();

    void mirror(const bool& direction);
    QPointF fingers() const;
    const bool& direction();

public slots:
    void slotTarget(QPointF point);

private:
    QRectF boundingRect() const override;
    void rotate();
    qreal getAngleFromLine(const QLineF &line);
    bool correctRotation(const qreal &angleToTarget);
    bool correctAngle(const qreal &angleToTarget, const qreal& left, const qreal& right);

private slots:
    void slotGameTimer();

private:
    QTimer *gameTimer;
    QPointF target;         // Положение курсора
    bool _direction;
};

#endif // HAND_H
