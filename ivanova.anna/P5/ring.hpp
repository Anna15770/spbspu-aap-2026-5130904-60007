#ifndef RING_HPP
#define RING_HPP

#include "shape.hpp"
#include <stdexcept>

namespace ivanova
{
  class Ring : public Shape
  {
    public:
      Ring(const point_t &center, double outer, double inner)
          : center_(center), outer_(outer), inner_(inner) {
        if (outer <= 0 || inner <= 0) {
          throw std::invalid_argument("bad ring radius");
        }
        if (inner >= outer) {
          throw std::invalid_argument("inner must be less than outer");
        }
      }

      double getArea() const override {
        const double pi = 3.14159265358979323846;
        return pi * (outer_ * outer_ - inner_ * inner_);
      }

      rectangle_t getFrameRect() const override {
        const double diameter_factor = 2.0;
        rectangle_t r;
        r.width = diameter_factor * outer_;
        r.height = diameter_factor * outer_;
        r.pos = center_;
        return r;
      }

      void move(double dx, double dy) override
      {
        center_.x += dx;
        center_.y += dy;
      }

      void move(const point_t &pos) override { center_ = pos; }

      void scale(double k) override
      {
        if (k <= 0) {
          throw std::invalid_argument("bad scale factor");
        }
        outer_ *= k;
        inner_ *= k;
      }

    private:
      point_t center_;
      double outer_;
      double inner_;
  };

}

#endif
