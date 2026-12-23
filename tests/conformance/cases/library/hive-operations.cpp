/* cf-test
purpose = "Sort, remove adjacent duplicates, reshape and transfer active blocks."
clauses = ["hive.operations", "hive.capacity"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
using namespace std;
int main() {
  hive<int> h({3, 1, 2, 2, 1, 6}, hive_limits(2, 2));
  auto p = &*h.begin();
  if (h.get_iterator(p) != h.begin())
    return 1;
  h.sort();
  if (h.unique() != 2)
    return 2;
  h.reshape({3, 4});
  h.shrink_to_fit();
  if (h.size() != 4 || h.capacity() != 4)
    return 3;
  hive<int> x({8, 9}, hive_limits(3, 3));
  h.splice(x);
  if (!x.empty() || h.size() != 6)
    return 4;
  int sum = 0;
  for (int i : h)
    sum += i;
  return sum + 13;
}
