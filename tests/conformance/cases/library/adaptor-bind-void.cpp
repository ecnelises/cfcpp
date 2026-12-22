/* cf-test
purpose = "The result of invoking a callable that returns void can be forwarded"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["func.bind.front","func.require"]
*/
#include <functional>
int main() {
  int x = 1;
  auto f = std::bind_front([&](int n) { x += n; }, 41);
  f();
  return x;
}
