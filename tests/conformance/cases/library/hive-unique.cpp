/* cf-test
purpose = "Remove only adjacent equivalent elements with exactly one predicate call per pair."
clauses = ["hive.operations"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <functional>
#include <hive>
using namespace std;
int main() {
  hive<int> h({11, 12, 21, 22, 23, 11, 31, 32}, hive_limits{2, 2});
  int n = 0;
  auto p = h.begin();
  auto removed = h.unique([&](int a, int b) {
    ++n;
    return a / 10 == b / 10;
  });
  if (removed != 4 || n != 7 || h.size() != 4 || p != h.begin() || *p != 11)
    return 1;
  int expected[]{11, 21, 11, 31};
  int i = 0;
  for (int x : h)
    if (x != expected[i++])
      return 2;
  h.sort(greater<int>{});
  if (h.unique() != 1 || h.size() != 3)
    return 3;
  return *h.begin() + *h.rbegin();
}
