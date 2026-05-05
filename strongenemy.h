#ifndef STRONGENEMY_H
#define STRONGENEMY_H

#include "commonenemy.h"

class StrongEnemy : public CommonEnemy
{
    Q_OBJECT
public:
    StrongEnemy(Scene *scene, Wise *wise);
    ~StrongEnemy() = default;
};

#endif // STRONGENEMY_H
