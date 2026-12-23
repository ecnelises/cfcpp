#include <bit>
#include <cmath>
#include <cstdio>

using Word = unsigned long long;
void emit(double result) { std::printf("%llx ", std::bit_cast<Word>(result)); }
int main() {
  Word a, b, c;
  while (std::scanf("%llx %llx %llx", &a, &b, &c) == 3) {
    double nu = std::bit_cast<double>(a);
    double x = std::bit_cast<double>(b);
    unsigned n = unsigned(std::bit_cast<double>(c));
    emit(std::cyl_bessel_j(nu, x));
    emit(std::cyl_neumann(nu, x));
    emit(std::cyl_bessel_i(nu, x));
    emit(std::cyl_bessel_k(nu, x));
    emit(std::sph_bessel(n, x));
    emit(std::sph_neumann(n, x));
    std::puts("");
  }
}
