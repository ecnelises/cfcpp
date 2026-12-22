/* cf-test
purpose = "The converting constructor decays a string literal to a character pointer"
clauses = ["any.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a = "*";
  return std::any_cast<const char *>(a)[0];
}
