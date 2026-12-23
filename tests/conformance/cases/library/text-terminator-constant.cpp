/* cf-test
purpose = "Allow a zero write and a character replacement during constant evaluation."
clauses = ["string.accessors","expr.const"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
constexpr bool check() {
  std::string a = "abc";
  auto q = a.data();
  q[a.size()] = 0;
  q[0] = 'z';
  return a == "zbc" && a.c_str()[3] == 0;
}
static_assert(check());
int main() { return check() ? 42 : 1; }
