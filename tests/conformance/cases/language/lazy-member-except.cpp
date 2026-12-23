/* cf-test
purpose = "Delay the exception specification and skip it for an ineligible member"
clauses = ["temp.inst","except.spec"]
mode = "run"
result = 42
*/
template <class D> struct B {
  int f() noexcept(noexcept(D::n()))
    requires requires { D::n(); }
  {
    return D::n();
  }
};
struct V : B<V> {
  static int n() noexcept { return 42; }
};
struct W : B<W> {};
template <class T>
concept Has = requires(T t) { t.f(); };
static_assert(!Has<W>);
int main() {
  V v{};
  static_assert(noexcept(v.f()));
  return v.f();
}
