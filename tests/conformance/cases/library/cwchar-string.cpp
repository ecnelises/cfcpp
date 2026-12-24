/* cf-test
purpose = "Handle terminators, padding and both mutable and const search results."
clauses = ["cwchar.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cwchar>
#include <type_traits>
int main() {
  wchar_t a[16] = L"************";
  if (std::wcsncpy(a, L"hi", 5) != a || a[3] || a[4] || a[5] != '*')
    return 1;
  std::wcscat(a, L"gh");
  std::wcsncat(a, L"er!", 2);
  if (std::wcscmp(a, L"higher") || std::wcslen(a) != 6 ||
      std::wcsncmp(a, L"hint", 2))
    return 2;
  const wchar_t *p = a;
  static_assert(
      std::is_same_v<decltype(std::wcsstr(p, L"gh")), const wchar_t *>);
  static_assert(std::is_same_v<decltype(std::wcspbrk(a, L"x")), wchar_t *>);
  if (std::wcsrchr(p, L'h') != p + 3 || std::wcschr(a, 0) != a + 6 ||
      std::wcsrchr(p, 0) != p + 6)
    return 3;
  if (std::wcsstr(a, L"ghe") != a + 2 || std::wcsstr(p, L"") != p ||
      std::wcspbrk(a, L"ae") != a + 4)
    return 4;
  return std::wcsspn(a, L"ghi") == 4 && std::wcscspn(a, L"gr") == 2 ? 42 : 5;
}
