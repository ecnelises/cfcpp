/* cf-test
purpose = "Move, replace, swap and assign both sequences with their comparison state."
clauses = ["flat.map.modifiers", "flat.map.cons", "flat.multiset.modifiers", "flat.multimap.cons", "flat.set.modifiers"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <flat_set>
using namespace std;
struct Order {
  bool rev;
  bool operator()(int a, int b) const { return rev ? a > b : a < b; }
};
int main() {
  flat_map<int, long, Order> a({{1, 20}, {3, 22}}, Order{false}),
      b({{4, 5}, {6, 7}}, Order{true});
  static_assert(noexcept(a.swap(b)));
  swap(a, b);
  if (!a.key_comp().rev || b.key_comp().rev || a.begin()->first != 6 ||
      b.values()[1] != 22)
    return 1;
  auto cols = move(b).extract();
  if (!b.empty() || cols.keys.size() != 2 || cols.values.size() != 2)
    return 2;
  cols.keys[1] = 7;
  b.replace(move(cols.keys), move(cols.values));
  auto c = b;
  a = c;
  if (a != b || a.key_comp().rev)
    return 3;
  b = move(a);
  c = {{2, 21}, {2, 21}, {1, 14}};
  if (!a.empty() || c.size() != 2 || b.at(7) != 22)
    return 4;
  flat_multiset<int> s{2, 2, 1};
  auto k = move(s).extract();
  flat_multiset<int> t;
  t.replace(move(k));
  s.swap(t);
  if (!t.empty() || s.count(2) != 2)
    return 5;
  return b.at(7) + b.at(1);
}
