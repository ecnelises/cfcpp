/* cf-test
purpose = "Allow null or aligned nonnull pointers when the requested extent is zero."
clauses = ["obj.lifetime","basic.life"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_start_lifetime_as = 202207}
*/
#include <memory>
#include <type_traits>
int main() {
  void *ptr = nullptr;
  int a;
  auto z = std::start_lifetime_as_array<int>(ptr, 0);
  auto p = std::start_lifetime_as_array<int>(&a, 0);
  return z == nullptr && p == &a ? 42 : 1;
}
