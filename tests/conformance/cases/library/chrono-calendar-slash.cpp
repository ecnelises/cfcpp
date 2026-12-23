/* cf-test
purpose = "Compose year, month and weekday selectors in both slash operand orders."
clauses = ["time.cal.operators", "time.cal.ymd", "time.cal.ymwd", "time.cal.ymwdlast"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

static_assert(2024y / June / 17 == 17d / 6 / 2024);
static_assert(2024 / (June / 17) == (17d / June) / 2024y);
static_assert(2024 / (last / 2) == (2 / last) / 2024y);
static_assert(2024y / June / last == (last / June) / 2024);
static_assert(2024y / June / Monday[3] == Monday[3] / 6 / 2024);
static_assert(2024 / (6 / Monday[3]) == (June / Monday[3]) / 2024y);
static_assert(2024y / June / Monday[last] == Monday[last] / 6 / 2024);
static_assert(2024 / (June / Monday[last]) == (Monday[last] / June) / 2024y);
int main() { return 42; }
