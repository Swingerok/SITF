#include "diflector.h"

Diflector::Diflector(Scene *scene, const qreal &radius, const qreal &startDeg, const qreal &spanDeg):
    TempItem{3, scene, 350}
    , radius(radius), startAngle(startDeg), spanAngle(spanDeg)
{

    setFlag(QGraphicsItem::ItemHasNoContents, false);

    protectTimer = new QTimer(this);

    connect(protectTimer, &QTimer::timeout, this, &Diflector::protect);

    protectTimer->start(1);

}

Diflector::~Diflector()
{
    delete protectTimer;
}

QRectF Diflector::boundingRect() const
{
    return {0, -radius, radius, 2 * radius};
}

void Diflector::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    QPen pen;
    pen.setWidth(5);
    pen.setBrush(QColor::fromRgb(rand()%100, rand()%100, rand()%150 + 100));

    painter->setPen(pen);

    painter->drawArc(boundingRect(), startAngle * 16, spanAngle * 16);

    Q_UNUSED(option);
    Q_UNUSED(widget);
}

void Diflector::protect()
{
    QList<QGraphicsItem *> items = _scene->items(QPolygonF() << mapToScene(0, -radius) << mapToScene(radius, -radius) << mapToScene(radius, radius) << mapToScene(0, radius));

    for (auto item : items) {
        emit deflect(item);
    }
}

