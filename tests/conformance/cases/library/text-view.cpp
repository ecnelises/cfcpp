/* cf-test
purpose = "String and view retain the counted sequence across conversion."
clauses = ["string.cons","string.accessors"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string_view v = "abc";
  std::string s(v);
  std::string_view w = s;
  return w == v ? 42 : 1;
}
