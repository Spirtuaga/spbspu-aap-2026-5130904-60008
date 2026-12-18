#include "diamond.hpp"

#include <cmath>
#include <stdexcept>

namespace bulgakov
{
  Diamond::Diamond(double diagonalX, double diagonalY, point_t center):
    diagonalX_(diagonalX),
    diagonalY_(diagonalY),
    center_(center)
  {
    if (!std::isfinite(diagonalX) || !std::isfinite(diagonalY) ||
        diagonalX <= 0.0 || diagonalY <= 0.0)
    {
      throw std::invalid_argument("Diamond diagonals must be positive and finite");
    }
    if (!std::isfinite(center.x) || !std::isfinite(center.y))
    {
      throw std::invalid_argument("Diamond center must be finite");
    }
  }

  double Diamond::getArea() const
  {
    return diagonalX_ * diagonalY_ / 2.0;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return rectangle_t{diagonalX_, diagonalY_, center_};
  }

  void Diamond::move(point_t point)
  {
    if (!std::isfinite(point.x) || !std::isfinite(point.y))
    {
      throw std::invalid_argument("Diamond position must be finite");
    }
    center_ = point;
  }

  void Diamond::move(double dx, double dy)
  {
    if (!std::isfinite(dx) || !std::isfinite(dy))
    {
      throw std::invalid_argument("Diamond offset must be finite");
    }
    center_.x += dx;
    center_.y += dy;
  }

  void Diamond::scale(double coefficient)
  {
    if (!std::isfinite(coefficient) || coefficient <= 0.0)
    {
      throw std::invalid_argument("Scale coefficient must be positive and finite");
    }
    diagonalX_ *= coefficient;
    diagonalY_ *= coefficient;
  }

  Shape *Diamond::clone() const
  {
    return new Diamond(*this);
  }
}
