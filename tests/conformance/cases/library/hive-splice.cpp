/* cf-test
purpose = "Transfer only active blocks and retarget existing iterators during splice, swap and move."
clauses = ["hive.operations", "hive.modifiers", "hive.cons"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
#include <iterator>
using namespace std;
int main() {
  hive<int> x(hive_limits{2, 2}), y(hive_limits{2, 4});
  x.reserve(10);
  x.insert({1, 2, 3});
  y.insert({9, 8, 7});
  auto p = x.begin(), q = prev(x.end());
  auto addr = &*q;
  auto capacity = y.capacity();
  y.splice(x);
  if (!x.empty() || x.capacity() != 6 || y.capacity() != capacity + 4 ||
      y.size() != 6)
    return 1;
  if (&*q != addr || q != y.get_iterator(addr) || next(q) != y.end() ||
      *prev(p) != 7)
    return 2;
  y.erase(p);
  swap(x, y);
  if (y.block_capacity_limits().max != 2 ||
      x.block_capacity_limits().max != 4 || q != x.get_iterator(addr))
    return 3;
  hive<int> z;
  z = move(x);
  if (q != z.get_iterator(addr) || q == z.end() || *q != 3 || !x.empty())
    return 4;
  z.splice(z);
  if (z.size() != 5)
    return 5;
  y.insert(12);
  z.splice(move(y));
  return *q + *z.begin() + *z.rbegin() + 18;
}
