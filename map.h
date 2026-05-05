#ifndef MAP_H
#define MAP_H

#include "object.h"
#include <QPixmap>
#include <QDebug>

class Map
{
public:
    explicit Map();
    ~Map() = default;

    const QPoint& position() const;
    void setPosition(QPoint newPosition);
    const QPixmap& map();
    void setMap(QPixmap map);

private:
    QPoint _position;
    QPixmap _map;
};

#endif // MAP_H
