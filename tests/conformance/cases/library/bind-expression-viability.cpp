/* cf-test
purpose = "An insufficient number of arguments for a placeholder prevents invocation"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
int id(int x) { return x; }
int main() {
  auto g = std::bind(id, _2);
  static_assert(!std::is_invocable_v<decltype(g), int>);
  return g(0, 42);
}
