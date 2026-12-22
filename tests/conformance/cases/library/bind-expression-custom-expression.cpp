/* cf-test
purpose = "A specialized bind-expression trait enables evaluation of a program-defined subexpression"
clauses = ["func.bind.isbind","func.bind.bind"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
using namespace std::placeholders;
struct Sum {
  constexpr int operator()(int x, int y) const { return x + y; }
};
template <> struct std::is_bind_expression<Sum> : std::true_type {};
int main() { return std::bind(std::multiplies<>{}, Sum{}, 2)(12, 9); }
