#ifndef SPRITEITEM_H
#define SPRITEITEM_H

#include <QGraphicsItem>
#include <QImage>

class SpriteItem : public QGraphicsItem
{
public:
    explicit SpriteItem(const QImage& img = QImage(), QGraphicsItem* parent = nullptr);

    void setImage(const QImage& img);
    const QImage& image() const { return _img; }

    // Смещение «левого-верхнего» угла изображения в локальных координатах
    void setOffset(qreal x, qreal y) { _offset.setX(x); _offset.setY(y); prepareGeometryChange(); }
    QPointF offset() const { return _offset; }

    // QGraphicsItem
    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter* p, const QStyleOptionGraphicsItem*, QWidget*) override;

private:
    QImage  _img;
    QPointF _offset{0,0}; // обычно (-w/2,-h/2) для центрирования
};

#endif // SPRITEITEM_H
