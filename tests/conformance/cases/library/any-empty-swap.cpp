/* cf-test
purpose = "Swapping with an empty wrapper transfers the value and reset disengages it"
clauses = ["any.modifiers","any.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a = 42, b;
  b.swap(a);
  if (a.has_value())
    return 1;
  a = b;
  b.reset();
  return b.has_value() ? 2 : std::any_cast<int>(a);
}
