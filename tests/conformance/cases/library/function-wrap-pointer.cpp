/* cf-test
purpose = "A stored function pointer is invoked with the erased signature"
clauses = ["func.wrap.func.con","func.wrap.func.inv"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int add(int x, int y) { return x + y; }
int main() {
  std::function<int(int, int)> f = add;
  return f(40, 2);
}
