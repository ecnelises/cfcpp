/* cf-test
purpose = "Convert numeric extrema and arithmetic reductions through atomic references."
clauses = ["atomics.ref.float", "atomics.ref.memop"]
mode = "run"
result = 42
years = [26]
*/
#include <atomic>
#include <limits>
constexpr int test() {
  float f = 10;
  std::atomic_ref<float> a(f);
  auto q = std::numeric_limits<float>::quiet_NaN();
  a.store_add(5);
  a.store_sub(3);
  if (a.fetch_max(5) != 12 || a.fetch_min(18) != 12)
    return 1;
  a.store_fmaximum_num(q);
  if (a.load() != 12)
    return 2;
  a.store_fminimum(q);
  float old = a.fetch_fmaximum_num(42);
  return old != old && a.load() == 42 ? 42 : 3;
}
static_assert(test() == 42);
int main() { return test(); }
