/* cf-test
purpose = "An assignment from nullptr removes a previously installed target"
clauses = ["func.wrap.func.con"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int next(int x) { return x + 2; }
int main() {
  std::function<int(int)> f;
  f = next;
  auto g = f;
  f = nullptr;
  return f ? 0 : g(40);
}
