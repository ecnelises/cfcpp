/* cf-test
purpose = "A member function pointer is invoked on the first wrapper argument"
clauses = ["func.wrap.func.inv"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct X {
  int n;
  int add(int x) const { return n + x; }
};
int main() {
  std::function<int(const X &, int)> f = &X::add;
  return f(X{40}, 2);
}
