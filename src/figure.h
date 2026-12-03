#ifndef FIGURE_H
#define FIGURE_H

// Базовый абстрактный класс для объектов, которые умеют рисоваться и стираться.
class Figure {
public:
    virtual ~Figure() = default;
    virtual void draw() const = 0;
    virtual void erase() const = 0;
};

#endif
