#include "spriteitem.h"
#include <QPainter>

SpriteItem::SpriteItem(const QImage& img, QGraphicsItem* parent)
    : QGraphicsItem(parent), _img(img)
{
    setCacheMode(QGraphicsItem::DeviceCoordinateCache);
}

void SpriteItem::setImage(const QImage& img)
{
    prepareGeometryChange();
    _img = img;
    update();
}

QRectF SpriteItem::boundingRect() const
{
    if (_img.isNull()) return QRectF(-16,-16,32,32);
    return QRectF(_offset.x(), _offset.y(), _img.width(), _img.height());
}

QPainterPath SpriteItem::shape() const
{
    QPainterPath path;
    path.addRect(boundingRect()); // прямоугольная форма; можно усложнить по альфе при желании
    return path;
}

void SpriteItem::paint(QPainter* p, const QStyleOptionGraphicsItem*, QWidget*)
{
    if (_img.isNull()) return;
    p->setRenderHint(QPainter::SmoothPixmapTransform, true);
    p->drawImage(_offset, _img);
}
