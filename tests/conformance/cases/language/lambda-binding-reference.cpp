/* cf-test
purpose = "Preserve the original declared type when an object is captured by reference."
clauses = ["expr.prim.lambda.capture", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
int main() {
  int x = 42;
  int &r = x;
  int dummy = 1;
  auto l = [&x]() {
    static_assert(std::is_same_v<decltype(x), int>);
    static_assert(std::is_same_v<decltype((x)), int &>);
    return 42;
  };
  return l();
}
