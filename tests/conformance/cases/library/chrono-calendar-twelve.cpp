/* cf-test
purpose = "Round trip each hour through the 12-hour clock convention."
clauses = ["time.12"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

int main() {
  for (int i = 0; i < 24; ++i) {
    hours h(i);
    if (is_am(h) == is_pm(h) || make24(make12(h), is_pm(h)) != h)
      return 1;
  }
  return !is_am(hours(-1)) && !is_pm(24h) ? 42 : 2;
}
