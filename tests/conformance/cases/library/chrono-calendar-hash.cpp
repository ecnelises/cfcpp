/* cf-test
purpose = "Use distinct fields as unordered keys even when dates normalize to the same day."
clauses = ["time.cal.ymd", "time.cal.ymwd", "time.hash"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <chrono>
#include <unordered_set>
using namespace std::chrono;
int main() {
  std::unordered_set<year_month_day> dates;
  dates.insert(2023y / February / 29);
  dates.insert(2023y / March / 1);
  std::unordered_set<year_month_weekday> nth;
  nth.insert(2024y / February / Thursday[5]);
  return dates.size() == 2 && nth.count(year_month_weekday(
                                  sys_days(2024y / February / 29))) == 1
             ? 42
             : 1;
}
