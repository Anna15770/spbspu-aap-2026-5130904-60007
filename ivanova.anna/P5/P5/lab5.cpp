#include <iostream>
#include <stdexcept>

#include "base-types.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "shape.hpp"
#include "square.hpp"

using namespace ivanova;

void printShape(Shape *s, const char *name) {
  rectangle_t fr = s->getFrameRect();
  std::cout << name << ": area = " << s->getArea() << ", frame = " << fr.width
            << " x " << fr.height << ", center = (" << fr.pos.x << ", "
            << fr.pos.y << ")\n";
}

void printAll(Shape **shapes, const char **names, int n) {
  double total = 0.0;
  double minX = 1e300, minY = 1e300;
  double maxX = -1e300, maxY = -1e300;

  for (int i = 0; i < n; i++) {
    printShape(shapes[i], names[i]);
    total += shapes[i]->getArea();

    rectangle_t fr = shapes[i]->getFrameRect();
    double left = fr.pos.x - fr.width / 2.0;
    double right = fr.pos.x + fr.width / 2.0;
    double bottom = fr.pos.y - fr.height / 2.0;
    double top = fr.pos.y + fr.height / 2.0;

    if (left < minX)
      minX = left;
    if (right > maxX)
      maxX = right;
    if (bottom < minY)
      minY = bottom;
    if (top > maxY)
      maxY = top;
  }

  std::cout << "Total area = " << total << "\n";
  std::cout << "Total frame = " << (maxX - minX) << " x " << (maxY - minY)
            << ", center = (" << (minX + maxX) / 2.0 << ", "
            << (minY + maxY) / 2.0 << ")\n";
}

void scaleRelative(Shape *s, point_t p, double k) {
  point_t c = s->getFrameRect().pos;

  s->move(p);
  s->scale(k);

  point_t newC;
  newC.x = p.x + k * (c.x - p.x);
  newC.y = p.y + k * (c.y - p.y);
  s->move(newC);
}

int main() {
  try {
    Rectangle r1({0.0, 0.0}, 4.0, 2.0);
    Rectangle r2({3.0, 1.0}, 2.0, 3.0);

    Square sq1({1.0, 1.0}, 2.0);
    Square sq2({-2.0, 3.0}, 1.5);

    Ring ring1({0.0, 0.0}, 3.0, 1.0);
    Ring ring2({5.0, -1.0}, 2.0, 0.5);

    Shape *shapes[6];
    shapes[0] = &r1;
    shapes[1] = &r2;
    shapes[2] = &sq1;
    shapes[3] = &sq2;
    shapes[4] = &ring1;
    shapes[5] = &ring2;

    const char *names[6] = {"Rectangle1", "Rectangle2", "Square1",
                            "Square2",    "Ring1",      "Ring2"};

    std::cout << "Before scaling:\n";
    printAll(shapes, names, 6);

    double px, py, k;
    std::cout << "\nEnter point x y and factor k: ";
    if (!(std::cin >> px >> py >> k)) {
      std::cerr << "Error: bad input\n";
      return 1;
    }
    if (k <= 0) {
      std::cerr << "Error: k must be positive\n";
      return 1;
    }

    point_t p;
    p.x = px;
    p.y = py;

    for (int i = 0; i < 6; i++) {
      scaleRelative(shapes[i], p, k);
    }

    std::cout << "\nAfter scaling:\n";
    printAll(shapes, names, 6);
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
