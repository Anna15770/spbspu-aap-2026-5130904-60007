#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "shape.hpp"
#include <stdexcept>

namespace ivanova {

  class Square: public Shape {
    public:
      Square(const point_t &center, double side): center_(center), side_(side)
      {
        if (side <= 0) {
          throw std::invalid_argument("bad square side");
        }
      }

      double getArea() const override
      {
        return side_ * side_;
      }

      rectangle_t getFrameRect() const override
      {
        rectangle_t r;
        r.width = side_;
        r.height = side_;
        r.pos = center_;
        return r;
      }

      void move(double dx, double dy) override
      {
        center_.x += dx;
        center_.y += dy;
      }

      void move(const point_t &pos) override
      {
        center_ = pos;
      }

      void scale(double k) override
      {
        if (k <= 0) {
          throw std::invalid_argument("bad scale factor");
        }
        side_ *= k;
      }

    private:
      point_t center_;
      double side_;
  };

}

#endif
