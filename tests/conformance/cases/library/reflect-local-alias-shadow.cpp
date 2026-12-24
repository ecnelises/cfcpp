/* cf-test
purpose = "Different blocks can declare aliases with the same name"
clauses = ["meta.reflection.scope", "meta.reflection.queries", "expr.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval bool check() {
  using X = long;
  auto first = ^^X;
  {
    using X = int;
    if (first == ^^X || dealias(^^X) != ^^int)
      return false;
  }
  return ^^X == first &&
         (dealias(first) == ^^long)&&parent_of(first) == current_function();
}
static_assert(check());
int main() { return 42; }
