/* cf-test
purpose = "A functor callable only as an rvalue is not a viable std::function target"
clauses = ["func.wrap.func.con"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct F {
  int operator()(int) && { return 0; }
};
static_assert(!std::is_constructible_v<std::function<int(int)>, F>);
int main() { return 42; }
