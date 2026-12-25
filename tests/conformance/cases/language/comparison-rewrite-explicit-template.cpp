/* cf-test
purpose = "A corresponding explicit-object operator!= template suppresses rewriting an implicit-object operator== template and vice versa."
clauses = ["over.match.oper", "basic.scope.scope"]
mode = "run"
years = [23, 26]
result = 42
*/
struct A {
  int value;
  template <class T> bool operator==(const T &) const { return false; }
  template <class T> bool operator!=(this const A &, const T &) { return true; }
};
struct B {
  int value;
  template <class T> bool operator==(this const B &, const T &) { return false; }
  template <class T> bool operator!=(const T &) const { return true; }
};
struct C {
  int value;
  template <class T> bool operator==(const T &) const { return true; }
  template <class T> bool operator!=(this C &, const T &) { return false; }
};
template <class T> constexpr bool can_neq = requires(const T &x) { 0 != x; };
static_assert(!can_neq<A>);
static_assert(!can_neq<B>);
static_assert(can_neq<C>);
int main() {
  const A a{1};
  const B b{2};
  const C c{3};
  return (a != 0 && b != 0 && !(0 != c)) ? 42 : 1;
}
