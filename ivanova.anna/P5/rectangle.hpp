#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"
#include <stdexcept>

namespace ivanova {

  class Rectangle: public Shape {
  public:
    Rectangle(const point_t &center, double width, double height)
    {
      center_ = center;
      width_ = width;
      height_ = height;

      if (width <= 0 || height <= 0) {
        throw std::invalid_argument("bad rectangle size");
      }
    }

    double getArea() const override
    {
      return width_ * height_;
    }

    rectangle_t getFrameRect() const override
    {
      rectangle_t r;
      r.width = width_;
      r.height = height_;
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
      width_ *= k;
      height_ *= k;
    }

  private:
    point_t center_;
    double width_;
    double height_;
  };

}

#endif
