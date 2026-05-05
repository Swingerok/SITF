#ifndef SEGMENT_H
#define SEGMENT_H

#include "enemy.h"
#include "bullet.h"

class Segment : public Enemy
{
    Q_OBJECT
public:
    Segment(const QPixmap& image, Scene* scene, Wise *wise, const int& id);
    ~Segment();

private slots:
    void lookAtWise();
    void shot();

signals:
    void destroyed(const int& id);


private:
    QTimer *lookTimer;
    QTimer *shotTimer;
    int id;
};

#endif // SEGMENT_H
