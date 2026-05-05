#ifndef DIFLECTOR_H
#define DIFLECTOR_H

#include "tempitem.h"

class Diflector : public TempItem
{
    Q_OBJECT
public:
    Diflector(Scene *scene,
              const qreal& radius = 30,
              const qreal& startDeg = -60,
              const qreal& spanDeg = 120);
    ~Diflector();

    void setAngles(qreal startDeg, qreal spanDeg);
    void setPenWidth(qreal w);
    void setColor(const QColor& c);

signals:
   void deflect(QGraphicsItem *item);

protected:
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private slots:
    void protect();

private:
    void rebuildPixmmap();

    qreal radius;
    qreal startAngle;
    qreal spanAngle;
    QTimer *protectTimer;
};

#endif // DIFLECTOR_H
