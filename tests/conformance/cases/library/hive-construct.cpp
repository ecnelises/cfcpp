/* cf-test
purpose = "Keep construction and assignment order with short final blocks and custom limits."
clauses = ["hive.cons", "hive.modifiers"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
#include <iterator>
using namespace std;
int main() {
  hive<int> h(9, hive_limits(3, 4));
  for (int x : h)
    if (x)
      return 1;
  h.assign(5, 7);
  auto q = h;
  if (q.block_capacity_limits().min != 3 || q.size() != 5)
    return 2;
  auto i = q.begin();
  hive<int> x(move(q));
  if (!q.empty() || i != x.begin())
    return 3;
  hive<int> y(hive_limits(2, 2));
  y = x;
  if (y.block_capacity_limits().max != 2 || y.size() != 5)
    return 4;
  y = {1, 2, 3, 4, 5};
  y.insert(6);
  y.insert(y.end(), 7);
  int n = 1;
  for (auto j = y.begin(); j != y.end(); ++j)
    if (*j != n++)
      return 5;
  y.assign(6, *i);
  int s = 0;
  for (int a : y)
    s += a;
  return s;
}
