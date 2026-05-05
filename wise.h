#ifndef WISE_H
#define WISE_H

#include "unit.h"
#include "camera.h"
#include "QKeyEvent"
#include "hand.h"

class Wise : public Unit, public Camera
{
    Q_OBJECT
public:
    explicit Wise(Scene *scene, const QPoint& startPos);
    ~Wise();

    const bool& direction();

    const Hand* hand();

    void setHand(Hand *newHand);

    const bool& attacked() const;
    void attack();

    const bool& diflected() const;
    void diflect();

    void receive_damage(const int& value);

    void moveBy(qreal dx, qreal dy);

private:
    void rotate(const bool& angle);
    void move(const int& pix);

public slots:
    void move(QKeyEvent *event);
    void enableDiflect();

private slots:
    void enableAttack();

signals:
    void damaged(const int& val);

private:
    bool _direction;
    bool _attacked;     //уже атаковал
    bool _diflected;    //уже блокировал
    QTimer *attackedTimer;
    QTimer *diflectedTimer;
    Hand *_hand;
};

#endif // WISE_H
