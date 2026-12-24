/* cf-test
purpose = "Keep excess decimal zeroes before the exponent and respect signed dynamic widths."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cwchar>
int main() {
  wchar_t b[1400];
  int n = std::swprintf(b, 1400, L"%.*e", 1200, 1.0);
  if (n != 1206 || b[0] != '1' || b[1] != '.' || std::wcscmp(b + 1202, L"e+00"))
    return 1;
  for (int i = 2; i < 1202; ++i)
    if (b[i] != '0')
      return 2;
  if (std::swprintf(b, 1400, L"%*.*d|%#.0x|%+.0d|-", -6, -1, 42, 0u, 0) < 0)
    return 3;
  return !std::wcscmp(b, L"42    ||+|-") ? 42 : 4;
}
