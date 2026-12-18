#include <cctype>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "base-types.hpp"
#include "composite-shape.hpp"
#include "diamond.hpp"
#include "polymorphic-composite-shape.hpp"
#include "rectangle.hpp"
#include "shape-utils.hpp"
#include "square.hpp"

int main()
{
  try
  {
    bulgakov::Rectangle rect(4.0, 2.0, bulgakov::point_t{0.0, 0.0});
    bulgakov::Diamond diamond(6.0, 4.0, bulgakov::point_t{2.0, 1.0});
    bulgakov::Square square(3.0, bulgakov::point_t{-1.0, 0.5});

    // Вложенная полиморфная составная фигура (уровень 2)
    bulgakov::PolymorphicCompositeShape innerGroup;
    innerGroup.append(bulgakov::Square(2.0, bulgakov::point_t{4.0, 4.0}));
    innerGroup.preappend(bulgakov::Diamond(2.0, 4.0, bulgakov::point_t{3.0, 2.0}));

    // Внешняя полиморфная составная фигура, включающая другую полиморфную составную фигуру (уровень 1)
    bulgakov::PolymorphicCompositeShape outerGroup;
    outerGroup.append(rect);
    outerGroup.append(static_cast<const bulgakov::Shape &>(innerGroup));
    outerGroup.add(1, bulgakov::Rectangle(1.0, 3.0, bulgakov::point_t{-2.0, -1.0}));

    // Основной контейнер CompositeShape для хранения полиморфных фигур
    bulgakov::CompositeShape shapes;
    shapes.append(rect);
    shapes.append(diamond);
    shapes.preappend(square);
    shapes.append(static_cast<const bulgakov::Shape &>(outerGroup));

    // Демонстрация merge / premerge / mergeAt с устранением дублирования по адресу
    std::size_t duplicateCount = 0;
    const bulgakov::CompositeShape mergedCopy = shapes.merge(shapes.at(0), &duplicateCount);
    (void)mergedCopy;

    bulgakov::CompositeShape extraGroup;
    extraGroup.append(bulgakov::Rectangle(2.0, 1.0, bulgakov::point_t{0.0, -3.0}));
    shapes.merge(std::move(extraGroup));

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "BEFORE\n";
    bulgakov::printShapes(std::cout, shapes);

    bulgakov::point_t pivot{};
    double k = 0.0;

    if (!(std::cin >> pivot.x >> pivot.y >> k))
    {
      std::cerr << "ERROR: expected three numbers: x y k\n";
      return 1;
    }

    char tail = '\0';
    while (std::cin.get(tail) && tail != '\n')
    {
      if (!std::isspace(static_cast<unsigned char>(tail)))
      {
        throw std::invalid_argument("Unexpected characters after scale");
      }
    }

    bulgakov::scaleAll(shapes, pivot, k);

    std::cout << "AFTER\n";
    bulgakov::printShapes(std::cout, shapes);
  }
  catch (const std::exception &error)
  {
    std::cerr << "ERROR: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
