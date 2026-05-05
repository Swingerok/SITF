#ifndef HPBAR_H
#define HPBAR_H

#include <QGraphicsItem>
#include <QPainter>

class HPBar : public QGraphicsItem
{
public:
    HPBar(int maxHp = 100);

    void damage(int val);
    void heal(int val);

    int currentHp() const { return m_currentHp; }
    int maxHp() const { return m_maxHp; }

    // обязательные для QGraphicsItem методы
    QRectF boundingRect() const override;
    void paint(QPainter *painter,
               const QStyleOptionGraphicsItem *option,
               QWidget *widget = nullptr) override;

private:
    int m_maxHp;
    int m_currentHp;
};

#endif // HPBAR_H
