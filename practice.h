#ifndef PRACTICE_H
#define PRACTICE_H

#include "level.h"

class Practice : public Level
{
    Q_OBJECT
public:
    explicit Practice(QWidget *parent = nullptr);
    ~Practice() = default;

protected:
    void moveBack(QKeyEvent *event);
    void keyPressEvent(QKeyEvent *event) override;
};

#endif // PRACTICE_H
