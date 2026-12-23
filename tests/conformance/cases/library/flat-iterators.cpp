/* cf-test
purpose = "Meet random access requirements while exposing only mapped objects for mutation."
clauses = ["flat.map.overview", "flat.map.defn", "flat.set.overview"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <flat_set>
#include <ranges>
using namespace std;
using M = flat_map<int, long>;
using S = flat_set<int>;
static_assert(random_access_iterator<M::iterator>);
static_assert(random_access_iterator<M::const_iterator>);
static_assert(ranges::random_access_range<const M>);
static_assert(random_access_iterator<S::iterator>);
static_assert(is_same_v<iter_reference_t<S::iterator>, const int &>);
static_assert(
    is_same_v<iter_reference_t<M::iterator>, pair<const int &, long &>>);
static_assert(is_same_v<iter_reference_t<M::const_iterator>,
                        pair<const int &, const long &>>);
static_assert(is_convertible_v<M::iterator, M::const_iterator>);
static_assert(!is_convertible_v<M::const_iterator, M::iterator>);
int main() {
  M m{{1, 1}, {2, 2}, {3, 3}};
  auto i = m.begin();
  i[2].second = 20;
  const M &c = m;
  if (!(i < c.end()) || !(2 + i == c.end() - 1) || c.cend() - i != 3 ||
      i - c.end() != -3)
    return 1;
  for (auto [k, v] : m)
    v += k;
  M::const_iterator j = ++i;
  if (j++->first != 2 || j != c.cend() - 1 || (*j).second != 23)
    return 2;
  m.rbegin()->second -= 1;
  m.begin()->second = 20;
  return c.crbegin()->second + c.cbegin()->second;
}
