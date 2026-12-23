/* cf-test
purpose = "Preserve strict key order through ordinary, hinted and bulk insertion."
clauses = ["flat.set.cons", "flat.set.modifiers"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <array>
#include <flat_set>
using namespace std;
int main() {
  flat_set<int> s{4, 2, 1, 2, 3, 4};
  auto [where, added] = s.emplace(2);
  if (added || where != s.begin() + 1 || *where != 2)
    return 1;
  if (*s.insert(s.cbegin(), 6) != 6 || *s.insert(s.end(), 0) != 0)
    return 2;
  int more[]{5, 7, 8};
  s.insert(sorted_unique, more, more + 3);
  s.insert_range(array<int, 3>{3, 10, 9});
  s.insert(sorted_unique, {2, 8, 11});
  s.emplace_hint(s.begin() + 2, 12);
  if (s.size() != 13 || s.max_size() < 13)
    return 3;
  for (int i = 0; i < 13; ++i)
    if (s.begin()[i] != i)
      return 4;
  auto p = s.erase(s.begin() + 2, s.end() - 2);
  return *p == 11 && s.erase(1) == 1 && s.erase(1) == 0 && *s.rbegin() == 12
             ? 42
             : 5;
}
