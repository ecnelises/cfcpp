/* cf-test
purpose = "Mutate through front and observe back on a single element"
clauses = ["range.single.view","view.interface.members"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
constexpr int test() {
  auto v = std::views::single(40);
  v.front() += 1;
  return v.back() + v.size();
}
static_assert(test() == 42);
int main() { return test(); }
