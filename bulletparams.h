#ifndef BULLETPARAMS_H
#define BULLETPARAMS_H
#include <QPixmap>

struct BulletParams {
    QPixmap image{":/stuff/kiss.png"};
    int damage{1};
    int speed{3};
};

#endif // BULLETPARAMS_H
