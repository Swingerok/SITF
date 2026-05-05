#ifndef UNIT_H
#define UNIT_H

#include "object.h"

class Unit : public Object
{
    Q_OBJECT
public:
    Unit(const int& id, Scene* scene, const int& maxHp, const QPixmap& pixmap, QGraphicsItem* parent = nullptr);
    ~Unit() = default;

    void receive_damage(const int& value);

    int getHp() const { return _currentHP; }
    int getMaxHp() const { return _maxHp; }
    int getArmor() const { return _armor; }
    void setArmor(int armor) { _armor = armor; }
    void reduceArmor(const int& val) { _armor -= val; }

    QGraphicsPixmapItem* sprite() const { return _sprite; }

private:
    int _maxHp;
    int _currentHP;
    int _armor;

    QGraphicsPixmapItem* _sprite;
};

#endif // UNIT_H
