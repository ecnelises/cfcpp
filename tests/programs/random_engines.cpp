#include <cstdio>
#include <random>

template <class Engine> bool check(unsigned long long expected) {
  Engine iterated;
  Engine skipped;
  for (int i = 0; i < 9999; ++i)
    iterated();
  skipped.discard(9999);
  return skipped == iterated && iterated() == expected && skipped() == expected;
}

int main() {
  if (!check<std::minstd_rand0>(1043618065u) ||
      !check<std::minstd_rand>(399268537u) ||
      !check<std::mt19937>(4123659995u) ||
      !check<std::mt19937_64>(9981545732273789042ull) ||
      !check<std::ranlux24_base>(7937952u) ||
      !check<std::ranlux48_base>(61839128582725ull) ||
      !check<std::ranlux24>(9901578u) ||
      !check<std::ranlux48>(249142670248501ull) ||
      !check<std::knuth_b>(1112339016u))
    return 1;
  std::puts("10000 outputs from each of 9 engines");
}
