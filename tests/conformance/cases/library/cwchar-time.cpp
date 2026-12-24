/* cf-test
purpose = "Combine literal non-ASCII wide characters with a calendar date."
clauses = ["cwchar.syn", "ctime.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <ctime>
#include <cwchar>
int main() {
  wchar_t s[40];
  std::tm t{};
  t.tm_year = 126;
  t.tm_mon = 1;
  t.tm_mday = 3;
  auto k = std::wcsftime(s, 40, L"\u65e5:%F", &t);
  return k == 12 && !std::wcscmp(s, L"\u65e5:2026-02-03") ? 42 : 1;
}
