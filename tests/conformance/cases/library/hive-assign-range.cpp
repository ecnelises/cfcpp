/* cf-test
purpose = "Consume a non-common input range once and maintain order during assignment."
clauses = ["hive.cons", "hive.modifiers"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
#include <ranges>
using namespace std;
int main() {
  int data[]{6, 7, 8};
  auto r = ranges::subrange(counted_iterator(data, 3), default_sentinel);
  hive v(from_range, r, hive_limits{1, 2}, allocator<int>{});
  v.assign_range(r);
  v.insert_range(r);
  int s = 0, n = 0;
  for (int x : v) {
    if (x != data[n % 3])
      return 1;
    s += x;
    ++n;
  }
  auto next = v.erase(++v.cbegin(), v.cend());
  if (next != v.end() || v.size() != 1 || *v.begin() != 6)
    return 2;
  v.assign(data, data + 3);
  v.insert({1, 2, 3});
  return v.size() == 6 ? s : 3;
}
