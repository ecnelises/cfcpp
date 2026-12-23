/* cf-test
purpose = "Preserve the terminator and characters through wide string assignment and append."
clauses = ["string.assign","string.op.append"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::wstring s(45, L'a');
  s = L"abc";
  s += L'1';
  return s == L"abc1" ? 42 : 1;
}
