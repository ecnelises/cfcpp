/* cf-test
purpose = "Reject an extra value even when the element type has a converting constructor."
clauses = ["array.overview", "dcl.init.aggr"]
mode = "diagnose"
code = "E.type.conversion"
*/
#include <array>
struct X {
  X(int) {}
};
int main() {
  std::array<X, 0> a{42}; // cf-fail
  return 1;
}
