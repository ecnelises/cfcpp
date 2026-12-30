/* cf-test
purpose = "Include the C headers after the C++ headers and use the same state object with both interfaces."
clauses = ["c.mb.wcs", "cwchar.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <clocale>
#include <cwchar>
#include <cuchar>
#include <wchar.h>
#include <uchar.h>
#include <type_traits>
static_assert(std::is_same_v<mbstate_t, std::mbstate_t>);
int main() {
  mbstate_t s{};
  std::mbstate_t *p = &s;
  return std::mbsinit(p) && ::mbsinit(&s) ? 42 : 1;
}
