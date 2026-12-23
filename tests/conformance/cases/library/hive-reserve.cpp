/* cf-test
purpose = "Keep element iterators valid during growth and reuse vacated positions."
clauses = ["hive.capacity", "hive.modifiers"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
using namespace std;
int main() {
  hive<int> h;
  auto first = h.insert(10);
  auto second = h.insert(11);
  h.reserve(100);
  auto third = h.insert(22);
  if (h.size() != 3 || h.capacity() < 100 || *first != 10 || *third != 22)
    return 1;
  if (h.erase(second) != third)
    return 2;
  h.emplace_hint(third, 10);
  int result = 0;
  for (int x : h)
    result += x;
  return result;
}
