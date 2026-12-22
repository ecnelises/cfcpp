/* cf-test
purpose = "A constexpr binder supports stored values and remaining arguments in constant evaluation"
clauses = ["func.bind.bind","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
constexpr int sub(int x, int y) { return x - y; }
constexpr auto g = std::bind(sub, _1, 3);
static_assert(g(45) == 42);
int main() { return g(45); }
