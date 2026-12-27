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

        if (left < min_x) {
            min_x = left;
        }
        if (right > max_x) {
            max_x = right;
        }
        if (bottom < min_y) {
            min_y = bottom;
        }
        if (top > max_y) {
            max_y = top;
        }
    }

    std::cout << "Total area = " << total << "\n";
    std::cout << "Total frame = "
              << (max_x - min_x) << " x " << (max_y - min_y)
              << ", center = ("
              << (min_x + max_x) * 0.5 << ", "
              << (min_y + max_y) * 0.5 << ")\n";
}

void scaleRelative(Shape* s, const point_t p, double k) {
  const point_t c = s->getFrameRect().pos;

  s->move(p);
  s->scale(k);

  point_t new_c;
  new_c.x = p.x + k * (c.x - p.x);
  new_c.y = p.y + k * (c.y - p.y);
  s->move(new_c);
}

int main() {
  try {
    const double half = 0.5;
    const point_t r1_c = {0.0, 0.0};
    const double r1_w = 4.0;
    const double r1_h = 2.0;

    const point_t r2_c = {3.0, 1.0};
    const double r2_w = 2.0;
    const double r2_h = 3.0;

    const point_t sq1_c = {1.0, 1.0};
    const double sq1_s = 2.0;

    const point_t sq2_c = {-2.0, 3.0};
    const double sq2_s = 1.5;

    const point_t ring1_c = {0.0, 0.0};
    const double ring1_outer = 3.0;
    const double ring1_inner = 1.0;

    const point_t ring2_c = {5.0, -1.0};
    const double ring2_outer = 2.0;
    const double ring2_inner = 0.5;

    Rectangle r1(r1_c, r1_w, r1_h);
    Rectangle r2(r2_c, r2_w, r2_h);

    Square sq1(sq1_c, sq1_s);
    Square sq2(sq2_c, sq2_s);

    Ring ring1(ring1_c, ring1_outer, ring1_inner);
    Ring ring2(ring2_c, ring2_outer, ring2_inner);

    Shape *shapes[6];
    shapes[0] = &r1;
    shapes[1] = &r2;
    shapes[2] = &sq1;
    shapes[3] = &sq2;
    shapes[4] = &ring1;
    shapes[5] = &ring2;

    const char* names[6] = {"Rectangle1", "Rectangle2", "Square1",
                            "Square2",    "Ring1",      "Ring2"};

    const int shapes_count = 6;
    const int error_code = 1;
    const int ok_code = 0;

    std::cout << "Before scaling:\n";
    printAll(shapes, names, 6);

    double px = 0.0;
    double py = 0.0;
    double k = 0.0;
    std::cout << "\nEnter point x y and factor k: ";
    if (!(std::cin >> px >> py >> k)) {
      std::cerr << "Error: bad input\n";
      return error_code;
    }
    if (k <= 0) {
      std::cerr << "Error: k must be positive\n";
      return error_code;
    }

    point_t p;
    p.x = px;
    p.y = py;

    for (int i = 0; i < 6; i++) {
      scaleRelative(shapes[i], p, k);
    }

    std::cout << "\nAfter scaling:\n";
    printAll(shapes, names, shapes_count);
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
