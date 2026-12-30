/* cf-test
purpose = "Reject a second inner initializer in an empty array."
clauses = ["array.zero", "dcl.init.aggr"]
mode = "diagnose"
code = "E.sema"
*/
#include <array>
int main() {
  std::array<int, 0> a{{}, {}}; // cf-fail
  return a.empty() ? 42 : 1;
}
