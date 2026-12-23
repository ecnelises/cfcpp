/* cf-test
purpose = "Release whole reserved blocks without disturbing active blocks or the end iterator."
clauses = ["hive.capacity", "hive.modifiers"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
using namespace std;
int main() {
  hive<int> h(hive_limits(3, 3));
  h.reserve(10);
  if (h.capacity() != 12)
    return 1;
  h.insert({1, 2, 3, 4, 5, 6});
  auto p = h.begin(), e = h.end();
  h.trim_capacity(7);
  if (h.capacity() != 9 || p != h.begin() || h.end() != e)
    return 2;
  h.trim_capacity();
  if (h.capacity() != 6 || p != h.begin() || h.end() != e)
    return 3;
  h.erase(p);
  h.trim_capacity();
  if (h.capacity() != 6 || h.size() != 5)
    return 4;
  h.clear();
  if (h.size() != 0)
    return 5;
  h.trim_capacity();
  return h.capacity() == 0 ? 42 : 6;
}
