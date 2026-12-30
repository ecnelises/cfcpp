/* cf-test
purpose = "A newly constructed stream position contains an initial conversion state."
clauses = ["c.mb.wcs", "fpos.members"]
mode = "run"
result = 42
hosted = true
*/
#include <clocale>
#include <cwchar>
#include <cuchar>
#include <ios>
int main() {
  std::fpos<std::mbstate_t> pos(42);
  auto s = pos.state();
  return std::mbsinit(&s) ? int(std::streamoff(pos)) : 0;
}
