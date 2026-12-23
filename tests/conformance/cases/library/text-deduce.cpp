/* cf-test
purpose = "Deduce character type from pointer and fill constructors."
clauses = ["string.cons","over.match.class.deduct"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::basic_string s("abc");
  std::basic_string b(3, 'c');
  return s == "abc" && b == "ccc" ? 42 : 1;
}
