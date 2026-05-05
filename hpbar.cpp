#include "hpbar.h"
#include <QtMath>

HPBar::HPBar(int maxHp)
    : m_maxHp(maxHp), m_currentHp(maxHp)
{
}

void HPBar::damage(int val)
{
    m_currentHp = qMax(0, m_currentHp - val);
    update(); // перерисовать
}

void HPBar::heal(int val)
{
    m_currentHp = qMin(m_maxHp, m_currentHp + val);
    update();
}

QRectF HPBar::boundingRect() const
{
    return QRectF(0, 0, 100, 15); // фиксированный размер полоски
}

void HPBar::paint(QPainter *painter,
                  const QStyleOptionGraphicsItem *,
                  QWidget *)
{
    // фон (красный)
    painter->setBrush(Qt::red);
    painter->drawRect(0, 0, 100, 15);

    // здоровье (зелёный)
    painter->setBrush(Qt::green);
    float ratio = (float)m_currentHp / m_maxHp;
    painter->drawRect(0, 0, 100 * ratio, 15);

    // рамка
    painter->setPen(Qt::black);
    painter->drawRect(0, 0, 100, 15);
}
