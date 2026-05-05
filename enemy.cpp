#include "enemy.h"

Enemy::Enemy(const int& id, Scene* scene, const int& hp, const QPixmap& pixmap, Wise* target)
    : Unit(id, scene, hp, pixmap),
      target(target)
{

}
