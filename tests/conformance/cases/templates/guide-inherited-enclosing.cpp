/* cf-test
purpose = "Preserve an outer class argument in a dependent inherited guide."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>

template <class T, int P> struct Base {
  int n;
  Base(T x) : n(P + x) {}
};
template <int P> struct Outer {
  template <class T> struct D : Base<T, P> {
    using B = Base<T, P>;
    using B::B;
  };
};
int main() {
  Outer<40>::D d(2);
  static_assert(std::is_same_v<decltype(d), Outer<40>::D<int>>);
  return d.n;
}
