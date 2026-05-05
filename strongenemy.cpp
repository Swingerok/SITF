#include "strongenemy.h"

StrongEnemy::StrongEnemy(Scene *scene, Wise *wise) :
    CommonEnemy{6, scene, wise, QPixmap(":/stuff/pie.png"), 3, 1000, 2, 700} {}
