/* cf-test
purpose = "Insert through pair and piecewise overloads and handle existing keys without constructing another mapped value."
clauses = ["flat.map.cons", "flat.map.modifiers", "flat.map.access"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <tuple>
using namespace std;
struct Item {
  int n;
  static inline int built;
  Item(int a, int b) : n(a + b) { ++built; }
};
int main() {
  flat_map<int, Item> m;
  auto res = m.try_emplace(3, 10, 12);
  if (!res.second || res.first->second.n != 22 ||
      m.try_emplace(3, 1, 2).second || Item::built != 1)
    return 1;
  auto p = m.try_emplace(m.cend(), 1, 12, 8);
  if (p != m.begin() || Item::built != 2)
    return 2;
  auto r = m.emplace(piecewise_construct, forward_as_tuple(5),
                     forward_as_tuple(7, 9));
  if (!r.second || r.first->second.n != 16 || Item::built != 3)
    return 3;
  auto q = m.insert(m.cend(), pair<short, Item>{2, Item(7, 8)});
  if (q->first != 2 || m.size() != 4 ||
      m.insert(pair<int, Item>(2, Item(0, 0))).second)
    return 4;
  return m.at(3).n + m.begin()->second.n;
}
