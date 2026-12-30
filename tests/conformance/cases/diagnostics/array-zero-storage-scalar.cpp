/* cf-test
purpose = "Reject a scalar supplied as the first element of a zero-length array."
clauses = ["array.zero", "dcl.init.aggr"]
mode = "diagnose"
code = "E.type.conversion"
*/
#include <array>
int main() {
  std::array<int, 0> a = {13}; // cf-fail
  return a.empty();
}
