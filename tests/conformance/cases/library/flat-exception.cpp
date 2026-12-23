/* cf-test
purpose = "Restore column invariants after failed mapped construction and failed bulk comparison."
clauses = ["flat.map.overview", "flat.map.modifiers", "flat.multiset.overview"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <flat_set>
using namespace std;
struct V {
  int n;
  explicit V(int v) : n(v) {
    if (v < 0)
      throw 11;
  }
};
struct Compare {
  bool *fail;
  bool operator()(int a, int b) const {
    if (*fail)
      throw 9;
    return a < b;
  }
};
int main() {
  flat_map<int, V> m;
  m.try_emplace(2, 0);
  try {
    m.try_emplace(1, -1);
    return 1;
  } catch (int n) {
    if (n != 11)
      return 2;
  }
  if (m.keys().size() != m.values().size() || m.contains(1))
    return 3;
  m.try_emplace(3, 21);
  bool fail = false;
  flat_multiset<int, Compare> s(Compare{&fail});
  s.insert(5);
  fail = true;
  try {
    s.insert({4, 9, 3});
    return 4;
  } catch (int n) {
    if (n != 9)
      return 5;
  }
  fail = false;
  s.clear();
  s.emplace(21);
  return m.at(3).n + *s.begin();
}
