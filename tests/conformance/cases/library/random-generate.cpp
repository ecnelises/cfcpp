/* cf-test
purpose = "Fill a range and iterator pair while retaining one generator state."
clauses = ["alg.rand.generate"]
years = [26]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
static_assert(__cpp_lib_ranges_generate_random == 202403L);
struct Generator {
  unsigned next = 0;
  static constexpr unsigned min() { return 0; }
  static constexpr unsigned max() { return 255; }
  constexpr unsigned operator()() { return next++; }
};
struct Scale {
  int calls = 0;
  constexpr int operator()(Generator &g) {
    ++calls;
    return 2 * g();
  }
};
constexpr int test() {
  Generator gen;
  unsigned data[4]{};
  int out[3]{};
  Scale scale;
  if (std::ranges::generate_random(data, gen) != data + 4 || data[3] != 3)
    return 1;
  if (std::ranges::generate_random(out, out + 3, gen, scale) != out + 3)
    return 2;
  return out[0] == 8 && out[2] == 12 && gen.next == 7 && scale.calls == 3 ? 42 : 3;
}
static_assert(test() == 42);
int main() { return test(); }
