#include "map.h"



Map::Map() :
    _map(QPixmap(":/stuff/forest2.png"))
    {}

const QPoint& Map::position() const
{
    return _position;
}

void Map::setPosition(QPoint newPosition)
{
    _position = newPosition;
}

const QPixmap& Map::map()
{
    return _map;
}

void Map::setMap(QPixmap map)
{
    _map = map;
}
