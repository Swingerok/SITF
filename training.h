#ifndef TRAINING_H
#define TRAINING_H

#include <QMainWindow>
#include "level.h"

class Training : public Level
{
    Q_OBJECT

public:
    explicit Training(QWidget *parent = nullptr);
    ~Training() = default;
};

#endif // TRAINING_H
