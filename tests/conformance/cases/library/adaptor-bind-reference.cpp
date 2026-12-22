/* cf-test
purpose = "Binding a reference_wrapper aliases the caller object for a member invocation"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["func.bind.front","func.require"]
*/
#include <functional>
struct X {
  int n;
  int add(int k) { return n += k; }
};
int main() {
  X x{40};
  auto f = std::bind_front(&X::add, std::ref(x));
  f(2);
  return x.n;
}
