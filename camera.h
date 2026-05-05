#ifndef CAMERA_H
#define CAMERA_H


class Camera {

public:
    explicit Camera():
        right(0), left(0){}
    void setRight(bool newRight) {right = newRight;}
    bool getRight() const {return !right;}

    void setLeft(bool newLeft) {left = newLeft;}
    bool getLeft() const {return !left;}

protected:
    bool right; //right reached
    bool left;  //left reached
};

#endif // CAMERA_H
