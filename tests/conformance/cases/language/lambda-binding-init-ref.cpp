/* cf-test
purpose = "Let a reference init-capture have its own declared type."
clauses = ["expr.prim.lambda.capture", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
int main() {
  int x = 42;
  int &r = x;
  int dummy = 1;
  auto l = [&v = x]() {
    static_assert(std::is_same_v<decltype(v), int &>);
    static_assert(std::is_same_v<decltype((v)), int &>);
    return 42;
  };
  return l();
}
