#include <cmath>
#include <cstdio>
#include <random>

// These fixed-seed checks compare moments with their theoretical values.
// They do not prescribe a sampling algorithm or a particular bit stream.
template <class D> bool moments(D dist, double mean, double variance) {
  std::mt19937_64 gen(5050);
  double sum = 0, square = 0;
  int count = 16384;
  for (int i = 0; i < count; ++i) {
    auto x = dist(gen);
    if (!(x >= dist.min() && x <= dist.max()))
      return false;
    double delta = double(x) - mean;
    sum += delta;
    square += delta * delta;
  }
  double bias = sum / count;
  double ratio = square / (count * variance);
  if (std::abs(bias) > 6 * std::sqrt(variance / count) ||
      !(ratio > 0.85 && ratio < 1.15)) {
    std::printf("mean %g variance %g bias %g ratio %g\n", mean, variance, bias,
                ratio);
    return false;
  }
  return true;
}

int main() {
  if (!moments(std::normal_distribution<>(-3, 2), -3, 4) ||
      !moments(std::lognormal_distribution<>(0, 0.5), std::exp(0.125),
               std::exp(0.25) * std::expm1(0.25)) ||
      !moments(std::exponential_distribution<>(2), 0.5, 0.25) ||
      !moments(std::gamma_distribution<>(0.25, 2), 0.5, 1) ||
      !moments(std::gamma_distribution<>(4, 2), 8, 16) ||
      !moments(std::chi_squared_distribution<>(5), 5, 10) ||
      !moments(std::fisher_f_distribution<>(6, 22), 1.1,
               2.0 * 22 * 22 * 26 / (6 * 400 * 18)) ||
      !moments(std::student_t_distribution<>(10), 0, 1.25) ||
      !moments(std::weibull_distribution<>(1, 3), 3, 9) ||
      !moments(std::extreme_value_distribution<>(), 0.5772156649015329,
               1.6449340668482264))
    return 1;
  if (!moments(std::bernoulli_distribution(0.25), 0.25, 0.1875) ||
      !moments(std::binomial_distribution<>(12, 0.25), 3, 2.25) ||
      !moments(std::binomial_distribution<>(2000, 0.1), 200, 180) ||
      !moments(std::negative_binomial_distribution<>(6, 0.5), 6, 12) ||
      !moments(std::geometric_distribution<>(0.25), 3, 12) ||
      !moments(std::poisson_distribution<>(3), 3, 3) ||
      !moments(std::poisson_distribution<>(2000), 2000, 2000) ||
      !moments(std::uniform_int_distribution<>(-4, 4), 0, 60.0 / 9) ||
      !moments(std::uniform_real_distribution<>(-3, 3), 0, 3))
    return 2;
  if (!moments(std::discrete_distribution<>{1, 2, 1}, 1, 0.5) ||
      !moments(std::piecewise_constant_distribution<>(
                   {0., 1., 3.}, [](double x) { return x < 1 ? 1 : 2; }),
               1.5, 0.75) ||
      !moments(std::piecewise_linear_distribution<>({0., 1.},
                                                    [](double x) { return x; }),
               2.0 / 3, 1.0 / 18))
    return 4;
  // Cauchy has no mean or variance. The middle half lies in [-1,1].
  std::mt19937_64 gen(5050);
  std::cauchy_distribution<> cauchy;
  int middle = 0;
  for (int i = 0; i < 16384; ++i)
    if (std::abs(cauchy(gen)) <= 1)
      ++middle;
  if (middle < 7800 || middle > 8584)
    return 3;
  std::puts("23 distribution checks with 16384 samples each");
}
