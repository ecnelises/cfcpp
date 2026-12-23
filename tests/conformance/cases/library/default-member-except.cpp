/* cf-test
purpose = "Request exception specifications through a containing class"
clauses = ["except.spec","meta.unary.prop"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
int source() { return 42; }
struct A {
  static int value() { return source(); }
};
template <class T> struct X {
  int i = T::value();
};
struct N {
  X<A> x;
};
static_assert(!std::is_nothrow_default_constructible_v<N>);
static_assert(!std::is_nothrow_default_constructible_v<X<A>>);
int main() {
  X<A> x;
  return x.i;
}
