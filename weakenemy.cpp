#include "weakenemy.h"

WeakEnemy::WeakEnemy(Scene *scene, Wise *wise) :
    CommonEnemy{5, scene, wise, QPixmap(":/stuff/neko.png"), 2, 700, 1, 1500} {}
