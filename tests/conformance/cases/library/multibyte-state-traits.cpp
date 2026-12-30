/* cf-test
purpose = "Include C headers first and round-trip the state through a stream position."
clauses = ["c.mb.wcs", "char.traits.typedefs", "fpos.members"]
mode = "run"
result = 42
hosted = true
*/
#include <uchar.h>
#include <wchar.h>
#include <clocale>
#include <cwchar>
#include <cuchar>
#include <type_traits>
#include <ios>
#include <string>
static_assert(std::is_same_v<std::char_traits<wchar_t>::state_type, mbstate_t>);
static_assert(
    std::is_same_v<std::char_traits<char>::state_type, std::mbstate_t>);
int main() {
  std::mbstate_t s{};
  std::streampos p(33);
  p.state(s);
  auto t = p.state();
  return std::mbsinit(&t) && std::streamoff(p) == 33 ? 42 : 1;
}
