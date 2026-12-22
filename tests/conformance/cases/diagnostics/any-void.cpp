/* cf-test
purpose = "The C++26 pointer overload mandates a non-void target"
clauses = ["any.nonmembers"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <any>
int main() {
  std::any a;
  std::any_cast<void>(&a); // cf-fail
}
