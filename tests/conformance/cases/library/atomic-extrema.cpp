/* cf-test
purpose = "Atomic floating extrema distinguish NaNs and the signs of zero."
clauses = ["atomics.types.float", "atomics.types.memop"]
mode = "run"
result = 42
years = [26]
*/
#include <atomic>
#include <cmath>
constexpr int run() {
  std::atomic<double> x(-0.0);
  if (!std::signbit(x.fetch_max(0.0)) || std::signbit(x.load()))
    return 2;
  x.store_fminimum(-0.0);
  if (!std::signbit(x.load()))
    return 3;
  x.store_fmaximum(NAN);
  if (!std::isnan(x.load()))
    return 4;
  if (!std::isnan(x.fetch_fminimum_num(42.0)))
    return 5;
  return x.load();
}
static_assert(run() == 42);
int main() { return run(); }
