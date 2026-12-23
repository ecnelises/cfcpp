// Integrate the three defining integrands directly with tanh-sinh
// quadrature. This host-only probe uses GCC's binary128 extension.
#include <bit>
#include <cstdio>
#include <quadmath.h>

using Wide = __float128;
using Word = unsigned long long;
const Wide pi = acosq(-1);
struct Point {
  Wide t, weight;
};
struct Integrals {
  Wide first, second, third;
};
struct Rule {
  Point points[641];
  int count;
  explicit Rule(int n) : count(4 * n) {
    for (int i = 0; i <= count; ++i) {
      Wide v = Wide(i) / n;
      Wide u = expq(-pi * sinhq(v));
      points[i] = {u / (1 + u), (pi / n) * coshq(v) * u / ((1 + u) * (1 + u))};
    }
  }
};

Integrals integrate(Wide k, Wide nu, Wide phi, const Rule &rule) {
  Integrals sum{};
  Wide m = k * k, b = (1 - k) * (1 + k);
  // For very negative characteristics change variables by
  // tan(t) = sqrt(1-nu) tan(theta) in the third integral.
  Wide stretch = sqrtq(1 - nu);
  Wide limit = nu < -1 ? atan2q(stretch * sinq(phi), cosq(phi)) : phi;
  for (int i = rule.count; i >= 0; --i) {
    Point node = rule.points[i];
    for (int side = 0; side < (i ? 2 : 1); ++side) {
      Wide theta = side ? (pi / 2 - phi) + phi * node.t : phi * node.t;
      Wide s, c;
      sincosq(theta, &s, &c);
      if (side) {
        Wide save = s;
        s = c;
        c = save;
      }
      Wide length = sqrtq(b + m * c * c);
      Wide w = phi * node.weight;
      sum.first += w / length;
      sum.second += w * length;
      if (nu < -1) {
        Wide t = side ? (pi / 2 - limit) + limit * node.t : limit * node.t;
        sincosq(t, &s, &c);
        if (side) {
          Wide save = s;
          s = c;
          c = save;
        }
        Wide a = (1 - nu) * c * c;
        sum.third += limit * node.weight *
                     sqrtq((a + s * s) / (a + b * s * s)) / stretch;
      } else {
        Wide d = nu < 0 ? 1 - nu * s * s : (1 - nu) + nu * c * c;
        sum.third += w / (d * length);
      }
    }
  }
  return sum;
}

void emit(Wide x) { std::printf("%llx ", std::bit_cast<Word>(double(x))); }
int main() {
  Rule normal(44), near(160);
  Word a, b, c;
  while (std::scanf("%llx %llx %llx", &a, &b, &c) == 3) {
    Wide k = std::bit_cast<double>(a), nu = std::bit_cast<double>(b),
         phi = std::bit_cast<double>(c);
    const Rule &rule = fabsq(k) > .99 || nu > .99 || nu < -100 ? near : normal;
    Integrals complete = integrate(k, nu, pi / 2, rule);
    emit(complete.first);
    emit(complete.second);
    emit(complete.third);
    if (fabsq(phi) >= 0x1p110) {
      emit(phi * (2 * complete.first / pi));
      emit(phi * (2 * complete.second / pi));
      emit(phi * (2 * complete.third / pi));
      std::puts("");
      continue;
    }
    Wide periods = roundq(phi / pi);
    Wide r = phi - periods * pi;
    Integrals piece = integrate(k, nu, fabsq(r), rule);
    emit(2 * periods * complete.first + copysignq(piece.first, r));
    emit(2 * periods * complete.second + copysignq(piece.second, r));
    emit(2 * periods * complete.third + copysignq(piece.third, r));
    std::puts("");
  }
}
