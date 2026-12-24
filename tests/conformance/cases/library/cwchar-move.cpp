/* cf-test
purpose = "Move overlapping wide characters and convert them through the global compatibility names."
clauses = ["cwchar.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cwchar>
#include <wchar.h>
int main() {
  wchar_t s[40] = L"42";
  wmemmove(s + 1, s, 3);
  if (wcscmp(s, L"442") || wcschr(s, L'2') != s + 2)
    return 1;
  return wcstol(s + 1, nullptr, 10);
}
