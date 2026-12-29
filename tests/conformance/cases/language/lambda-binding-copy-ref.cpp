/* cf-test
purpose = "Preserve the declared reference type when the capture stores a copy."
clauses = ["expr.prim.lambda.capture", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
int main() {
  int x = 42;
  int &r = x;
  int dummy = 1;
  auto l = [r]() {
    static_assert(std::is_same_v<decltype(r), int &>);
    static_assert(std::is_same_v<decltype((r)), const int &>);
    return 42;
  };
  return l();
}
