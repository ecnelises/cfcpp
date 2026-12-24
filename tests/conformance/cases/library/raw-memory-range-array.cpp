/* cf-test
purpose = "Keep the pointer type when constructing nested arrays through ranges."
clauses = ["specialized.construct", "specialized.destroy"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
using Row = int[2][3];
constexpr int run() {
  auto p = std::allocator<Row>{}.allocate(1);
  auto q = std::ranges::construct_at(p);
  static_assert(std::is_same_v<decltype(q), Row *>);
  int n = (*q)[0][0] + (*q)[1][2];
  std::ranges::destroy_at(p);
  std::allocator<Row>{}.deallocate(p, 1);
  return n + 42;
}
static_assert(run() == 42);
int main() { return run(); }
