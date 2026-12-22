/* cf-test
purpose = "Rvalue any_cast moves the target while the wrapper continues to contain an object"
clauses = ["any.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
#include <string>
int main() {
  std::any a = std::string("ok");
  auto s = std::any_cast<std::string>(std::move(a));
  return s == "ok" && a.has_value() ? 42 : 0;
}
