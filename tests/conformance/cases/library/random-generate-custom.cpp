/* cf-test
purpose = "Dispatch bulk generation to generator and distribution members."
clauses = ["alg.rand.generate"]
years = [26]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
struct Gen {
  int batches = 0;
  unsigned next = 0;
  static constexpr unsigned min() { return 0; }
  static constexpr unsigned max() { return 255; }
  unsigned operator()() { return next++; }
  void generate_random(unsigned (&range)[3]) {
    ++batches;
    for (auto &v : range)
      v = (*this)();
  }
};
struct Dist {
  int batches = 0;
  unsigned operator()(Gen &g) { return 1 + g(); }
  void generate_random(unsigned (&range)[3], Gen &g) {
    ++batches;
    for (auto &v : range)
      v = (*this)(g);
  }
};
int main() {
  Gen gen;
  Dist dist;
  unsigned data[3]{};
  std::ranges::generate_random(data, gen);
  if (gen.batches != 1 || data[2] != 2)
    return 1;
  auto end = std::ranges::generate_random(data, gen, dist);
  return end == data + 3 && dist.batches == 1 && data[2] == 6 ? 42 : 2;
}
