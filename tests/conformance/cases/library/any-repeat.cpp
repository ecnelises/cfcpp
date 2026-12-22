/* cf-test
purpose = "Repeated reset and replacement handle differing sizes and alignment"
clauses = ["any.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a;
  for (int i = 0; i < 43; ++i) {
    a.emplace<int>(i);
    a.reset();
    a.emplace<long>(i);
  }
  return std::any_cast<long>(a);
}
