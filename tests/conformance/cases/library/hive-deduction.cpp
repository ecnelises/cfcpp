/* cf-test
purpose = "Deduce the value type from a range, an iterator pair and an initializer list."
clauses = ["hive.cons", "hive.overview"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
using namespace std;
int main() {
  int a[]{2, 3, 4, 7};
  hive x(from_range, a, hive_limits(3, 7));
  hive y(a, a + 4);
  hive z{1, 2, 3, 4};
  static_assert(is_same_v<decltype(x), hive<int>>);
  static_assert(is_same_v<decltype(y), hive<int>>);
  static_assert(is_same_v<decltype(z), hive<int>>);
  int total = 0;
  for (auto e : x)
    total += e;
  for (auto e : y)
    total += e;
  for (auto e : z)
    total += e;
  return total;
}
