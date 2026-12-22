/* cf-test
purpose = "Self copy and swap preserve the value and the specified self move exchanges through a temporary"
clauses = ["any.assign","any.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a = 42;
  a = a;
  a.swap(a);
  a = std::move(a);
  return std::any_cast<int>(a);
}
