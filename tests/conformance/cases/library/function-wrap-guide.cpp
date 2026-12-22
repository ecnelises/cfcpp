/* cf-test
purpose = "Function pointer deduction produces the corresponding function signature"
clauses = ["func.wrap.func.con"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int next(int x) { return x + 1; }
int main() {
  std::function f(next);
  return f(41);
}
