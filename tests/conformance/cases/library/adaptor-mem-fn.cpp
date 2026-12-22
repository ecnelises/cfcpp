/* cf-test
purpose = "The adaptor invokes a member function on an object and on a pointer"
clauses = ["func.memfn","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct X {
  int n;
  constexpr int add(int m) const noexcept { return n + m; }
};
constexpr auto f = std::mem_fn(&X::add);
static_assert(f(X{40}, 2) == 42);
int main() {
  X x{40};
  return f(&x, 2);
}
