/* cf-test
purpose = "Do not default-initialize a nonempty array whose elements have a deleted default constructor."
clauses = ["array.zero", "dcl.init.aggr"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <array>
struct X {
  X() = delete;
};
int main() {
  std::array<X, 1> a{}; // cf-fail
  return 0;
}
