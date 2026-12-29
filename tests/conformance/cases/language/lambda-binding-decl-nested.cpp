/* cf-test
purpose = "Preserve the declaration through two layers of reference capture."
clauses = ["expr.prim.lambda.capture", "dcl.type.decltype"]
mode = "run"
result = 42
*/
#include <type_traits>
int main() {
  int n = 42;
  auto l = [&]() {
    return [&] {
      static_assert(std::is_same_v<decltype(n), int>);
      return n;
    }();
  };
  return l();
}
