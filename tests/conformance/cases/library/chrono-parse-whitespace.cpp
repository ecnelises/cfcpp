/* cf-test
purpose = "Whitespace commands, ordinary spaces and unknown commands have distinct matching rules."
clauses = ["time.parse"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;

int main() {
  std::istringstream s(" \t\t% 2020%q~12  05!");
  year_month_day d;
  s >> parse("%n%t%t%% %Y%q~%m %d", d);
  if (!s || d != year(2020) / 12 / 5 || s.get() != '!')
    return 1;
  std::istringstream b("2021");
  b >> parse("%n%Y", d);
  return b.fail() && d == year(2020) / 12 / 5 ? 42 : 2;
}
