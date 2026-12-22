/* cf-test
purpose = "Identity returns a mutable reference for an lvalue argument"
clauses = ["func.identity"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
static_assert(std::is_same_v<decltype(std::identity{}(1)), int &&>);
int main() {
  int n = 1;
  std::identity{}(n) = 42;
  return n;
}
