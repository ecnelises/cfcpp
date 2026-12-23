/* cf-test
purpose = "Return old and new counts correctly across unary and compound operators."
clauses = ["time.duration.arithmetic", "time.duration.observer"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;
constexpr int check() {
  seconds x(9);
  if ((x++).count() != 9 || (++x).count() != 11 || (--x).count() != 10 ||
      (x--).count() != 10)
    return 1;
  x *= 7;
  x += minutes(1);
  x -= seconds(8);
  x /= 5;
  if (x.count() != 23 || -x != -23s || +x != 23s)
    return 2;
  x %= seconds(11);
  x += seconds(43);
  x %= 43;
  return x.count() + 41;
}
static_assert(check() == 42);
int main() { return check(); }
