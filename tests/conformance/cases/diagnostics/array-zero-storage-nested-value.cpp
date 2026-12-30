/* cf-test
purpose = "Reject a nested list that would require an actual element."
clauses = ["array.zero", "dcl.init.aggr"]
mode = "diagnose"
code = "E.sema"
*/
#include <array>
int main() {
  std::array<int, 0> a{{1}}; // cf-fail
  return a.empty() ? 42 : 1;
}
