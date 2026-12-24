/* cf-test
purpose = "Construct objects and arrays of const elements with rebound allocators."
clauses = ["expr.const", "util.smartptr.shared.create"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
constexpr int f() {
  auto p = std::allocate_shared<int>(std::allocator<char>(), 42);
  auto q = std::allocate_shared<const int[]>(std::allocator<int>(), 5, 42);
  return *p == q[4] ? *p : 1;
}
static_assert(f() == 42);
int main() { return f(); }
