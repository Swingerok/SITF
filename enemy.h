#ifndef ENEMY_H
#define ENEMY_H

#include "unit.h"
#include "wise.h"
#include "scene.h"

class Enemy : public Unit
{
    Q_OBJECT
public:

    Enemy(const int& id, Scene* scene, const int& hp, const QPixmap& pixmap, Wise* target);

    ~Enemy() = default;

    Wise* getTarget() const { return target; }
    void setTarget(Wise* newTarget) { target = newTarget; }

protected:
    Wise *target;
};

#endif // ENEMY_H
