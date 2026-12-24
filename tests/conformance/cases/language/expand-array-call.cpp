/* cf-test
purpose = "Evaluate a runtime range factory once while determining its extent separately"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
int calls;
std::array<int, 2> f() {
  ++calls;
  return {20, 22};
}
int main() {
  int n = 0;
  template for (auto x : f()) { n += x; }
  return calls == 1 ? n : 1;
}
