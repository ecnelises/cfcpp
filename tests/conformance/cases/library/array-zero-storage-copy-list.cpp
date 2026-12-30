/* cf-test
purpose = "Retain aggregate copy-list initialization with an empty inner list."
clauses = ["array.zero", "dcl.init.aggr"]
mode = "run"
result = 42
*/
#include <array>
int main() {
  std::array<int, 0> a = {{}};
  return a.empty() ? 42 : 1;
}
