/* cf-test
purpose = "Compose month fields in either order and carry month offsets into adjacent years."
clauses = ["time.cal.md", "time.cal.mdlast", "time.cal.mwd", "time.cal.mwdlast", "time.cal.ym", "time.cal.operators"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
static_assert((29d / February).ok() && !(31d / April).ok());
static_assert((1d / 12) == December / 1);
static_assert((last / February).month() == February);
static_assert((8 / Monday[3]) == (Monday[3] / August));
static_assert((Monday[last] / 3) == (March / Monday[last]));
static_assert((2020y / January - months(13)) == 2018y / December);
static_assert((2020y / 1 + years(1)) == 2021y / January);
static_assert((2020y / January) - (2018y / 12) == months(13));
static_assert(February / 29 < March / 1);
static_assert(2020y / January < 2020y / February);
int main() {
  auto m = 1980y / July;
  m += months(6);
  m -= years(1);
  return (1983y / July - m).count();
}
