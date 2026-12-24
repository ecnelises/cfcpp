/* cf-test
purpose = "Select C23 width modifiers, fast types and alternate binary prefixes."
clauses = ["cwchar.syn", "c.files", "cstdint.syn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <cstdint>
#include <cwchar>
int main() {
  wchar_t buf[128];
  int k = std::swprintf(buf, 128, L"%#b %#08B %w8d %wf16u %w64d", 42u, 2u, -12,
                        999999u, std::int64_t(4294967298LL));
  if (k < 0 || std::wcscmp(buf, L"0b101010 0B000010 -12 999999 4294967298"))
    return 1;
  unsigned a, b;
  std::int8_t i;
  std::uint_fast16_t j;
  std::int64_t l;
  if (std::swscanf(buf, L"%b %b %w8d %wf16u %w64d", &a, &b, &i, &j, &l) != 5)
    return 2;
  return b == 2 && i == -12 && j == 999999 && l == 4294967298LL ? a : 3;
}
