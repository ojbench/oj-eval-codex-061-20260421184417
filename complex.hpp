#ifndef SJTU_COMPLEX_HPP
#define SJTU_COMPLEX_HPP

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace sjtu {

class divided_by_zero final : public std::exception {
public:
  divided_by_zero() = default;
  ~divided_by_zero() = default;
  const char *what() const noexcept override { return "complex divided by zero!"; }
};

inline int sign(double x) {
  const double eps = 1e-6;
  return (x > eps) - (x < -eps);
}

class complex {
private:
  double a, b; // a + bi

public:
  complex() : a(0.0), b(0.0) {}
  complex(double a_) : a(a_), b(0.0) {}
  complex(double a_, double b_) : a(a_), b(b_) {}

  double &real() { return a; }
  double &imag() { return b; }

  complex operator-() const { return complex(-a, -b); }
  complex operator~() const { return complex(a, -b); }

  complex operator+(const complex &rhs) const { return complex(a + rhs.a, b + rhs.b); }
  complex operator-(const complex &rhs) const { return complex(a - rhs.a, b - rhs.b); }
  complex operator*(const complex &rhs) const { return complex(a * rhs.a - b * rhs.b, a * rhs.b + b * rhs.a); }
  complex operator/(const complex &rhs) const {
    if (std::fabs(rhs.a) < 1e-6 && std::fabs(rhs.b) < 1e-6) throw divided_by_zero();
    double denom = rhs.a * rhs.a + rhs.b * rhs.b;
    return complex((a * rhs.a + b * rhs.b) / denom, (b * rhs.a - a * rhs.b) / denom);
  }

  complex &operator+=(const complex &rhs) { a += rhs.a; b += rhs.b; return *this; }
  complex &operator-=(const complex &rhs) { a -= rhs.a; b -= rhs.b; return *this; }
  complex &operator*=(const complex &rhs) { double na = a * rhs.a - b * rhs.b; double nb = a * rhs.b + b * rhs.a; a = na; b = nb; return *this; }
  complex &operator/=(const complex &rhs) {
    if (std::fabs(rhs.a) < 1e-6 && std::fabs(rhs.b) < 1e-6) throw divided_by_zero();
    double denom = rhs.a * rhs.a + rhs.b * rhs.b;
    double na = (a * rhs.a + b * rhs.b) / denom;
    double nb = (b * rhs.a - a * rhs.b) / denom;
    a = na; b = nb; return *this;
  }

  bool operator==(const complex &rhs) const { return std::fabs(a - rhs.a) < 1e-6 && std::fabs(b - rhs.b) < 1e-6; }

  explicit operator bool() const { return !(std::fabs(a) < 1e-6 && std::fabs(b) < 1e-6); }

  friend std::ostream &operator<<(std::ostream &os, const complex &x) {
    os.setf(std::ios::fixed);
    os << std::setprecision(6);
    double ra = (std::fabs(x.a) < 1e-6 ? 0.0 : x.a);
    double rb = (std::fabs(x.b) < 1e-6 ? 0.0 : x.b);
    os << ra;
    if (sign(rb) < 0) os << "-" << std::fabs(rb) << "i";
    else os << "+" << std::fabs(rb) << "i";
    return os;
  }
};

} // namespace sjtu

#endif // SJTU_COMPLEX_HPP
