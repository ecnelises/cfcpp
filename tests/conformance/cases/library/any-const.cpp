/* cf-test
purpose = "The const any_cast overloads return aliases with const qualification"
clauses = ["any.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  const std::any a = 42;
  auto p = std::any_cast<const int>(&a);
  return p && p == &std::any_cast<const int &>(a) ? *p : 0;
}
