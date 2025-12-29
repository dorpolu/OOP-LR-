#pragma once

class Figure {
public:
    virtual ~Figure() {}
    virtual void update() = 0;
    virtual void draw() = 0;
    virtual bool isFinished() const = 0;
};