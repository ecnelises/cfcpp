/* cf-test
purpose = "A mutable lvalue reference cannot be obtained from const any"
clauses = ["any.nonmembers"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <any>
int main() {
  const std::any a(42);
  return std::any_cast<int &>(a); // cf-fail
}
