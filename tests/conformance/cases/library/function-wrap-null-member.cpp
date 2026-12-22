/* cf-test
purpose = "A null member pointer constructs an empty function"
clauses = ["func.wrap.func.con"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct X {
  int n;
};
int main() {
  int X::*p = nullptr;
  std::function<int(X &)> f = p;
  return f ? 1 : 42;
}
