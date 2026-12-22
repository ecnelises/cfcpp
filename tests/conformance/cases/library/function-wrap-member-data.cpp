/* cf-test
purpose = "A reference returned by a data member target aliases the argument"
clauses = ["func.wrap.func.inv"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct X {
  int n;
};
int main() {
  std::function<int &(X &)> get = &X::n;
  X x{1};
  get(x) = 42;
  return x.n;
}
