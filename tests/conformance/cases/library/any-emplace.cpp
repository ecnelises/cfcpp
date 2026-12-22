/* cf-test
purpose = "Replacing the contained value returns an alias for the new object"
clauses = ["any.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a = 2.0;
  auto &n = a.emplace<int>(41);
  return ++n;
}
