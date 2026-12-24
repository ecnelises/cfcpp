/* cf-test
purpose = "Format signed numbers, alternate forms, dynamic precision, counts and padding."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
stdout = "-00042 0x2a 0 0.125 Hi   !"
*/
#include <cwchar>
int main() {
  wchar_t str[128];
  int n = -1;
  auto size = std::swprintf(str, 128, L"%+06d %#x %#.0o %n%.*f %-5ls!", -42,
                            0x2au, 0u, &n, 3, 0.125, L"Hi");
  if (size < 0)
    return 1;
  std::wprintf(L"%ls", str);
  if (std::wcscmp(str, L"-00042 0x2a 0 0.125 Hi   !"))
    return 2;
  return n == 14 && size == 26 ? 42 : 3;
}
