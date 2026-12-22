/* cf-test
purpose = "A moved-to wrapper can still invoke the source target"
clauses = ["func.wrap.func.con"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int main() {
  std::function<int()> f = []() { return 42; };
  auto g = std::move(f);
  return g();
}
