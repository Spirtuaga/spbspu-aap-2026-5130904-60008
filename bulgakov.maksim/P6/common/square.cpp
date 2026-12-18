#include "square.hpp"

#include <cmath>
#include <stdexcept>

namespace bulgakov
{
  Square::Square(double side, point_t center):
    side_(side),
    center_(center)
  {
    if (!std::isfinite(side) || side <= 0.0)
    {
      throw std::invalid_argument("Square side must be positive and finite");
    }
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument("Square center must be finite");
    }
  }

  double Square::getArea() const
  {
    return side_ * side_;
  }

  rectangle_t Square::getFrameRect() const
  {
    return rectangle_t{side_, side_, center_};
  }

  void Square::move(point_t point)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
    {
      throw std::invalid_argument("Square position must be finite");
    }
    center_ = point;
  }

  void Square::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Square offset must be finite");
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Square::scale(double coefficient)
  {
    if (!std::isfinite(coefficient) || coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive and finite");
    }
    side_ *= coefficient;
  }

  Shape *Square::clone() const
  {
    return new Square(*this);
  }
}
