/* cf-test
purpose = "Reorder arguments along an alias chain in a namespace."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "run"
result = 42
*/
#include <type_traits>

namespace api {
template <class T, class U> struct Pair {
  T a;
  U b;
};
template <class V, class W> using Rev = Pair<W, V>;
} // namespace api
template <class D> using IntPair = api::Rev<int, D>;
int main() {
  IntPair p{char(20), 22};
  static_assert(std::is_same_v<decltype(p), api::Pair<char, int>>);
  return p.a + p.b;
}
