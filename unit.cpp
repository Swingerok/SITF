#include "unit.h"

Unit::Unit(const int& id, Scene* scene, const int& maxHp, const QPixmap& pixmap, QGraphicsItem* parent)
    : Object(id, pixmap, scene, parent),
      _maxHp(maxHp),
      _currentHP(maxHp),
      _armor(0),
      _sprite(new QGraphicsPixmapItem(pixmap, this)) // спрайт — ребёнок юнита
{
    _sprite->setZValue(1); // чтобы был поверх
}

void Unit::receive_damage(const int& value)
{
    int absorbedValue = value - _armor;
    if (absorbedValue > 0) {
        _currentHP -= absorbedValue;
    }
    if (_currentHP <= 0) {
        Object::destroy();
    }
}
