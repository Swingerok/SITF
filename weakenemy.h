#ifndef WEAKENEMY_H
#define WEAKENEMY_H

#include "commonenemy.h"
#include <QPainter>

class WeakEnemy : public CommonEnemy
{
    Q_OBJECT
public:
    WeakEnemy(Scene *scene, Wise *wise);
    ~WeakEnemy() = default;
};

#endif // WEAKENEMY_H
