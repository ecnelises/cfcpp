/* cf-test
purpose = "Check post-increment and compound operations on all basic fields."
clauses = ["time.cal.day.members", "time.cal.month.members", "time.cal.year.members", "time.cal.wd.members"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

constexpr bool check() {
  auto d = 1d;
  if (d++ != 1d || ++d != 3d || d-- != 3d || --d != 1d)
    return false;
  d += days(13);
  d -= days(7);
  auto m = December;
  if (m++ != December || ++m != February || m-- != February || --m != December)
    return false;
  m -= months(14);
  m += months(3);
  auto w = Sunday;
  if (w-- != Sunday || --w != Friday || w++ != Friday || ++w != Sunday)
    return false;
  w -= days(8);
  w += days(12);
  auto y = 0y;
  if (y-- != 0y || --y != -2y || y++ != -2y || ++y != 0y)
    return false;
  y -= years(6);
  y += years(2);
  return d == 7d && m == January && w == Thursday && y == -4y;
}
static_assert(check());
int main() { return check() ? 42 : 0; }
