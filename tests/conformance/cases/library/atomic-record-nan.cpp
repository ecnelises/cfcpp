/* cf-test
purpose = "Use value representations when comparing NaNs in class subobjects."
clauses = ["atomics.types.operations", "bit.cast"]
mode = "run"
result = 42
*/
#include <atomic>
#include <bit>
struct Number {
  double d;
};
int main() {
  Number n{std::bit_cast<double>(0x7ff8000000000001ull)};
  Number expected{std::bit_cast<double>(0x7ff8000000000002ull)};
  std::atomic<Number> a(n);
  if (a.compare_exchange_weak(expected, {1.}))
    return 1;
  if (std::bit_cast<unsigned long long>(expected.d) != 0x7ff8000000000001ull)
    return 2;
  if (!a.compare_exchange_strong(expected, {42.}))
    return 3;
  return a.load().d;
}
