/* cf-test
purpose = "Function pointer keys have a stable hash for a single execution"
clauses = ["unord.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int f() { return 42; }
int main() {
  auto h = std::hash<decltype(&f)>{};
  return h(&f) == h(&f) ? 42 : 1;
}
