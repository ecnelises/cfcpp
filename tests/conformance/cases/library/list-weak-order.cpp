/* cf-test
purpose = "Synthesize weak ordering from a less-than operator."
clauses = ["list.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
struct X {
  int v;
  bool operator<(const X &t) const { return v < t.v; }
};
int main() {
  std::list<X> a, b;
  a.push_back({1});
  b.push_back({2});
  static_assert(std::is_same_v<decltype(a <=> b), std::weak_ordering>);
  return a < b ? 42 : 1;
}
