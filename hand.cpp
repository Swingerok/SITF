#include "hand.h"
#include <iostream>

static const double Pi = 3.14159265358979323846264338327950288419717;
static double TwoPi = 2.0 * Pi;

static qreal normalizeAngle(qreal angle)
{
    while (angle < 0)
        angle += TwoPi;
    while (angle > TwoPi)
        angle -= TwoPi;
    return angle;
}

Hand::Hand(Scene* scene)
    : Object{1, QPixmap(":/stuff/hand.png"), scene},
      _direction(1)
{
    gameTimer = new QTimer(this);

    connect(gameTimer, &QTimer::timeout, this, &Hand::slotGameTimer);

    gameTimer->start(10);
}

Hand::~Hand()
{
    delete gameTimer;
}

void Hand::slotTarget(QPointF point)
{
    target = point;
    rotate();
}

QRectF Hand::boundingRect() const
{
    return {-70, -40, 140, 81};
}


void Hand::slotGameTimer()
{
    rotate();
}

void Hand::rotate() {
    QLineF lineToTarget(QPoint(-70, -40), mapFromScene(target));
    QLineF line(mapToScene(0, 0), target);
    // Угол поворота в направлении к цели
    qreal angleToTarget = getAngleFromLine(line);

    if (correctRotation(angleToTarget)) {
        return;
    }

    angleToTarget = getAngleFromLine(lineToTarget);

    if (angleToTarget >= 0 && angleToTarget < Pi) {
        // Rotate left
        setTransformOriginPoint(70, 0);
        setRotation(rotation() - angleToTarget * 180 /Pi - 90);
    } else if (angleToTarget <= TwoPi && angleToTarget > Pi) {
        // Rotate right
        setTransformOriginPoint(-70, 0);
        setRotation(rotation() + (angleToTarget - TwoPi) * (-180) / Pi - 90);
    }
}

bool Hand::correctRotation(const qreal& angleToTarget) {        // ограничиваем угол наклона руки, чтобы она не вертелась как ошпаренная
    if (_direction) {
        return correctAngle(angleToTarget, 3.90745, 6.22113);
    } else {
        return correctAngle(angleToTarget, 0.230313, 2.30468);
    }
}

bool Hand::correctAngle(const qreal& angleToTarget, const qreal& left, const qreal& right)
{
    if (angleToTarget <= left) {
        return true;
    } else if (angleToTarget >= right) {
        return true;
    }
    return false;
}

qreal Hand::getAngleFromLine(const QLineF& line) {
    qreal angleToTarget = ::acos(line.dx() / line.length());
    if (line.dy() < 0) {
        angleToTarget = TwoPi - angleToTarget;
    }
    return normalizeAngle((Pi - angleToTarget) + Pi / 2);
}

void Hand::mirror(const bool& direction) {
    int transf = direction ? 1 : -1;
    setTransformOriginPoint(boundingRect().center());
    setTransform(QTransform().scale(transf, 1));
    moveBy(transf * 185, 0);
    _direction = direction;
    if (_direction) {
        setTransformOriginPoint(-70, 0);
    } else {
        setTransformOriginPoint(70, 0);
    }
    setRotation(0);
}

QPointF Hand::fingers() const
{
    return mapToScene(boundingRect().topRight());
}

const bool &Hand::direction()
{
    return _direction;
}
