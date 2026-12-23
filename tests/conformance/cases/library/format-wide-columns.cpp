/* cf-test
purpose = "A wide character fill applies to columns and truncation keeps surrogate pairs intact."
clauses = ["format.string.std", "format.functions"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
int main() {
  auto a = std::format(L"{:界^4} {:.2} {:.1}", L"A", L"😀x", L"😀x");
  return a == L"界A界界 😀 " ? 42 : 1;
}
