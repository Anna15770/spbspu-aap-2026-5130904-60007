#include <iostream>
#include <stdexcept>
#include <limits>

#include "base-types.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "shape.hpp"
#include "square.hpp"

using namespace ivanova;

void printShape(Shape *s, const char* name) {
  const rectangle_t fr = s->getFrameRect();
  std::cout << name << ": area = " << s->getArea() << ", frame = " << fr.width
            << " x " << fr.height << ", center = (" << fr.pos.x << ", "
            << fr.pos.y << ")\n";
}

void printAll(Shape** shapes, const char** names, int n) {
    double total = 0.0;
    const double inf = std::numeric_limits<double>::max();
    double min_x = inf;
    double min_y = inf;
    double max_x = -inf;
    double max_y = -inf;

    for (int i = 0; i < n; i++) {
        printShape(shapes[i], names[i]);
        total += shapes[i]->getArea();

        const rectangle_t fr = shapes[i]->getFrameRect();
        const double half = 0.5;
        const double left = fr.pos.x - fr.width * half;
        const double right = fr.pos.x + fr.width * half;
        const double bottom = fr.pos.y - fr.height * half;
        const double top = fr.pos.y + fr.height * half;

        if (left < min_x)
            min_x = left;
        if (right > max_x)
            max_x = right;
        if (bottom < min_y)
            min_y = bottom;
        if (top > max_y)
            max_y = top;
    }

    std::cout << "Total area = " << total << "\n";
    std::cout << "Total frame = "
              << (max_x - min_x) << " x " << (max_y - min_y)
              << ", center = ("
              << (min_x + max_x) * 0.5 << ", "
              << (min_y + max_y) * 0.5 << ")\n";
}

void scaleRelative(Shape *s, const point_t p, double k) {
  const point_t c = s->getFrameRect().pos;

  s->move(p);
  s->scale(k);

  point_t new_C;
  new_C.x = p.x + k * (c.x - p.x);
  new_C.y = p.y + k * (c.y - p.y);
  s->move(new_C);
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
