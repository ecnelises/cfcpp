/* cf-test
purpose = "A default-constructed any has no value and reports typeid(void)"
clauses = ["any.cons","any.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a;
  return !a.has_value() && a.type() == typeid(void) ? 42 : 0;
}
