/* cf-test
purpose = "Use an immediate query to compute a runtime value"
clauses = ["meta.reflection.queries", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval auto classify(info r) {
  if (is_type(r))
    return 42;
  return 0;
}
int main() { return classify(^^int); }
