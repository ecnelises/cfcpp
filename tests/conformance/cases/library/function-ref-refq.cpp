/* cf-test
purpose = "An rvalue-only member is not invocable using the borrowed lvalue"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
struct X {
  int n;
  int add(int x) && { return n + x; }
};
int main() {
  X x{40};
  static_assert(!std::is_constructible_v<std::function_ref<int(int)>,
                                         decltype(std::cw<&X::add>), X &>);
  return 42;
}
