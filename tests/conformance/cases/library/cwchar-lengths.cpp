/* cf-test
purpose = "Round trip promoted integers, counts, size types and long double through wide fields."
clauses = ["cwchar.syn", "c.files", "cstdarg.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstddef>
#include <cstdint>
#include <cwchar>
int main() {
  wchar_t buf[160];
  signed char n1 = 0;
  short n2 = 0;
  long n3 = 0;
  long long n4 = 0;
  std::ptrdiff_t n5 = 0;
  int k = std::swprintf(buf, 160, L"%hhd%hhn %hu%hn %lld%ln %zu%lln %jd%tn %Lf",
                        -42, &n1, 65535, &n2, -9223372036854775807LL - 1, &n3,
                        std::size_t(42), &n4, std::intmax_t(99), &n5, 1.25L);
  if (k < 0)
    return 1;
  if (n1 != 3 || n2 != 9 || n3 != 30 || n4 != 33 || n5 != 36)
    return 2;
  if (std::wcscmp(buf, L"-42 65535 -9223372036854775808 42 99 1.250000"))
    return 3;
  signed char b;
  unsigned short s;
  long long l;
  std::size_t z;
  std::intmax_t i;
  long double d;
  if (std::swscanf(buf, L"%hhd %hu %lld %zu %jd %Lf", &b, &s, &l, &z, &i, &d) !=
      6)
    return 4;
  return b == -42 && s == 65535 && l == (-9223372036854775807LL - 1) &&
                 i == 99 && d == 1.25L
             ? int(z)
             : 5;
}
