/* cf-test
purpose = "Format a calendar value through the wide character interface when cwchar precedes ctime."
clauses = ["ctime.syn", "cwchar.syn"]
mode = "run"
result = 42
*/
#include <cwchar>
#include <ctime>
int main() {
  std::tm x{};
  x.tm_year = 124;
  x.tm_mon = 1;
  x.tm_mday = 3;
  wchar_t s[12];
  if (std::wcsftime(s, 12, L"%Y-%m-%d", &x) != 10)
    return 1;
  return std::wcscmp(s, L"2024-02-03") == 0 ? 42 : 2;
}
