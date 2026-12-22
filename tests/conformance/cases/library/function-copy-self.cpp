/* cf-test
purpose = "Self assignment and subsequent copies preserve independent mutable targets"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.inv"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
struct A {
  int n;
  int operator()() { return ++n; }
};
int main() {
  std::copyable_function<int()> f = A{40};
  f = f;
  auto g = f;
  return f() == 41 && g() == 41 ? g() : 0;
}
