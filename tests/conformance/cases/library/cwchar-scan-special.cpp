/* cf-test
purpose = "Recognize floating special values and accept a long decimal field."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
#include <cwchar>
int main() {
  double a, b, c;
  if (std::swscanf(L"-infinity +NaN 42.00", L"%lf %lf %lf", &a, &b, &c) != 3 ||
      !std::isinf(a) || a >= 0 || !std::isnan(b) || c != 42)
    return 1;
  wchar_t data[160];
  std::wmemset(data, L'0', 128);
  std::wcscpy(data + 128, L"42.125x");
  int n = 0;
  float f = 0;
  if (std::swscanf(data, L"%f%n", &f, &n) != 1 || f != 42.125f || n != 134)
    return 2;
  return 42;
}
