/* cf-test
purpose = "Use wide stop pointers for signed extrema, hexadecimal reals and overflow."
clauses = ["cwchar.syn", "cerrno.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cerrno>
#include <climits>
#include <cwchar>
int main() {
  wchar_t *end = nullptr;
  if (std::wcstoll(L"-9223372036854775808!", &end, 10) != LLONG_MIN ||
      *end != '!')
    return 1;
  if (std::wcstoull(L"18446744073709551616!", &end, 10) != ULLONG_MAX ||
      *end != '!' || errno != ERANGE)
    return 2;
  if (std::wcstoul(L"  0x2A\u4e00", &end, 0) != 42 || *end != L'\u4e00')
    return 3;
  if (std::wcstof(L"-0x1.5p+5!", &end) != -42.f || *end != '!')
    return 4;
  if (std::wcstold(L"4.2e1x", &end) != 42.L || *end != 'x')
    return 5;
  return int(std::wcstod(L"4.2e1", nullptr));
}
