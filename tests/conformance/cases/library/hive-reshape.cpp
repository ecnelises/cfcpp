/* cf-test
purpose = "Retain compatible storage while changing block limits and keep every element."
clauses = ["hive.capacity", "hive.operations"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
using namespace std;
int main() {
  hive<int> h(hive_limits{1, 6});
  h.reserve(8);
  h.insert({1, 2, 3, 4, 5, 6, 7});
  auto p = h.begin(), e = h.end();
  int *a = &*p;
  h.reshape({2, 7});
  if (h.begin() != p || h.end() != e || &*p != a || h.capacity() != 8)
    return 1;
  h.reshape({2, 3});
  if (h.size() != 7 || h.block_capacity_limits().max != 3 || h.capacity() > 9)
    return 2;
  h.sort();
  int n = 0;
  for (auto v : h)
    if (v != ++n)
      return 3;
  h.reshape({5, 5});
  if (h.capacity() != 10 || h.size() != 7)
    return 4;
  h.reserve(21);
  h.shrink_to_fit();
  return h.capacity() == 10 ? 42 : 5;
}
