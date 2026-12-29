/* cf-test
purpose = "Model the const view of a non-mutable lambda even without an evaluated access."
clauses = ["expr.prim.lambda.capture", "expr.prim.id.unqual"]
mode = "run"
result = 42
*/
#include <type_traits>
int main() {
  int x = 42;
  int &r = x;
  int dummy = 1;
  auto l = [=]() {
    static_assert(std::is_same_v<decltype(x), int>);
    static_assert(std::is_same_v<decltype((x)), const int &>);
    return 42;
  };
  return l();
}
