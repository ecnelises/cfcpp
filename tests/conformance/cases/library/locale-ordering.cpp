/* cf-test
purpose = "Check strict string ordering through the classic locale call operator."
clauses = ["locale.operators"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int main() {
  std::locale a = std::locale::classic();
  std::string b = "a", c = "zz";
  return a(b, c) && !a(c, b) && !a(b, b) ? 42 : 1;
}
