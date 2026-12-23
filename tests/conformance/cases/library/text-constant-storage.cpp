/* cf-test
purpose = "During constant evaluation allocate, append an alias, shorten the string and release the allocation."
clauses = ["string.capacity","string.require","expr.const"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
constexpr int f() {
  std::string s(33, '!');
  s.append(s);
  s.resize(2);
  s.shrink_to_fit();
  return s == "!!" ? 42 : 3;
}
static_assert(f() == 42);
int main() { return f(); }
