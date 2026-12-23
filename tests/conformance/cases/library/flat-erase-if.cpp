/* cf-test
purpose = "Filter all four adaptors stably and invoke the predicate once per element."
clauses = ["flat.map.erasure", "flat.set.erasure", "flat.multimap.erasure", "flat.multiset.erasure"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <flat_set>
using namespace std;
int main() {
  flat_map<int, int> a{{3, 2}, {2, 4}, {1, 10}};
  flat_multimap<int, int> b{{2, 1}, {2, 2}, {2, 3}, {1, 4}, {1, 5}};
  flat_set<int> s{9, 12, 10};
  flat_multiset<int> t{2, 5, 2, 1};
  int calls = 0;
  if (erase_if(a,
               [&](auto v) {
                 ++calls;
                 return v.second == 4;
               }) != 1 ||
      a.count(2))
    return 1;
  if (erase_if(b,
               [&](auto v) {
                 ++calls;
                 return v.second % 2 == 0;
               }) != 2 ||
      b.size() != 3)
    return 2;
  if (b.begin()[1].second != 1 || b.begin()[2].second != 3 ||
      b.begin()->second != 5)
    return 3;
  if (erase_if(s,
               [&](int x) {
                 ++calls;
                 return x % 2;
               }) != 1 ||
      s.size() != 2)
    return 4;
  if (erase_if(t,
               [&](int x) {
                 ++calls;
                 return x == 2;
               }) != 2 ||
      t.size() != 2)
    return 5;
  return calls == 15 && *s.begin() == 10 && *t.rbegin() == 5 ? 42 : 6;
}
