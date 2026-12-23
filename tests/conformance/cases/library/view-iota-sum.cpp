/* cf-test
purpose = "Iterate a bounded sequence in a constant expression"
clauses = ["range.iota.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
constexpr int test() {
  int n = 0;
  for (int i : v::iota(1, 10))
    n += i;
  return n - 3;
}
static_assert(test() == 42);
int main() { return test(); }
