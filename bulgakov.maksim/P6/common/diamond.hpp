#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "shape.hpp"

namespace bulgakov
{
  class Diamond : public Shape
  {
  public:
    Diamond(double diagonalX, double diagonalY, point_t center);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape *clone() const override;

  private:
    double diagonalX_;
    double diagonalY_;
    point_t center_;
  };
}

#endif
