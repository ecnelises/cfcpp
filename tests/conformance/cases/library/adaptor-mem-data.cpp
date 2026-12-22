/* cf-test
purpose = "A data member adaptor returns an assignable reference through reference_wrapper"
clauses = ["func.memfn","func.require"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct X {
  int n;
};
int main() {
  X x{1};
  auto p = std::mem_fn(&X::n);
  p(std::ref(x)) = 42;
  return x.n;
}
