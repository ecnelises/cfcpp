/* cf-test
purpose = "Restore a live character sequence within allocator-provided storage."
clauses = ["obj.lifetime","basic.life"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_start_lifetime_as = 202207}
*/
#include <memory>
#include <type_traits>
#include <cstring>
int main() {
  std::allocator<unsigned char> a;
  auto p = a.allocate(8);
  unsigned char old[] = {40, 0, 0, 0, 2, 0, 0, 0};
  for (unsigned i = 0; i < 8; ++i)
    std::construct_at(p + i, old[i]);
  auto q = std::start_lifetime_as_array<unsigned char>(p, 8);
  int n = q[0] + q[4];
  a.deallocate(p, 8);
  return n;
}
