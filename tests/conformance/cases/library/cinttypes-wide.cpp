/* cf-test
purpose = "Saturate wide signed input and retain the first unconverted character."
clauses = ["cinttypes.syn"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <cerrno>
#include <inttypes.h>
constexpr auto r = imaxdiv(-17, 5);
static_assert(r.quot == -3 && r.rem == -2);
int main() {
  const wchar_t *s = L" \t-92233720368547758099+";
  wchar_t *end;
  errno = 0;
  auto value = wcstoimax(s, &end, 0);
  if (errno != ERANGE || value != INTMAX_MIN || *end != L'+')
    return 1;
  return imaxabs(wcstoimax(L" -0X2A!", &end, 16));
}
