/* cf-test
purpose = "Recover parameters in derived order and convert the fixed argument."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>

template <class T, class U, class V> struct F {
  int n;
  F(T t, U u, V v) : n(t + u + v) {}
};
template <class T, class U> struct G : F<U, T, int> {
  using G::F::F;
};
int main() {
  G g(true, char(39), short(2));
  static_assert(std::is_same_v<decltype(g), G<char, bool>>);
  return g.n;
}
