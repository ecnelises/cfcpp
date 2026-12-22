/* cf-test
purpose = "A bound data member can return a mutable reference to the stored object"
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
};
int main() {
  auto f = std::bind_front(&X::n, X{42});
  int &y = f();
  return y;
}
