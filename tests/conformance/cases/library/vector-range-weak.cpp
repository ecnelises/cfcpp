/* cf-test
purpose = "Synthesize weak ordering from a less-than operation."
clauses = ["vector.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
struct N {
  int i;
  friend bool operator<(N a, N b) { return a.i < b.i; }
};
int main() {
  std::vector<N> a{{42}}, b{{44}};
  auto r = a <=> b;
  static_assert(std::is_same_v<decltype(r), std::weak_ordering>);
  return r < 0 ? 42 : 0;
}
