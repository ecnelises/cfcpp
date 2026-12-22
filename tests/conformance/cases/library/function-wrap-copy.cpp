/* cf-test
purpose = "A copied target has independent mutable state"
clauses = ["func.wrap.func.con"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct Count {
  int n;
  int operator()() { return ++n; }
};
int main() {
  std::function<int()> f = Count{40};
  auto g = f;
  f();
  return g() == 41 ? f() : 0;
}
