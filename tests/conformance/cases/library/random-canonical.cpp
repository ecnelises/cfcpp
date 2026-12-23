/* cf-test
purpose = "Distinguish floating accumulation from equal-sized integer groups."
clauses = ["rand.util.canonical"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
struct Six {
  unsigned calls = 0;
  static constexpr unsigned min() { return 10; }
  static constexpr unsigned max() { return 15; }
  unsigned operator()() {
    ++calls;
    return calls == 1 ? 15 : 13;
  }
};
int main() {
  Six gen;
  auto value = std::generate_canonical<double, 2>(gen);
#if __cplusplus >= 202603L
  if (gen.calls != 2 || value != 0.75)
    return 1;
  if (std::generate_canonical<float, 0>(gen) != 0 || gen.calls != 2)
    return 2;
#else
  if (gen.calls != 1 || value != 5.0 / 6.0)
    return 3;
  if (std::generate_canonical<float, 0>(gen) != 0.5f || gen.calls != 2)
    return 4;
#endif
  return 42;
}
