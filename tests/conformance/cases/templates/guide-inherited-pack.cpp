/* cf-test
purpose = "Match an inherited constructor with an expanded class parameter pack."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>

template <class... T> struct Base {
  int n;
  Base(T... v) : n((v + ... + 0)) {}
};
template <class... U> struct D : Base<U...> {
  using Base<U...>::Base;
};
int main() {
  D d(30, 10, char(2));
  static_assert(std::is_same_v<decltype(d), D<int, int, char>>);
  return d.n;
}
