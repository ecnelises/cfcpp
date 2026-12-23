/* cf-test
purpose = "Restore both columns when a predicate exits partway through stable compaction."
clauses = ["flat.multimap.erasure", "flat.multimap.overview"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
using namespace std;
int main() {
  flat_multimap<int, int> m{{1, 10}, {2, 20}, {3, 30}, {4, 40}};
  try {
    erase_if(m, [](auto v) {
      if (v.first == 4)
        throw 42;
      return v.first == 2;
    });
    return 1;
  } catch (int n) {
    if (m.keys().size() != m.values().size())
      return 2;
    for (auto x : m)
      if (x.first * 10 != x.second)
        return 3;
    m.emplace(7, n);
    return m.find(7)->second;
  }
}
