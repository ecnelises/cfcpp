/* cf-test
purpose = "Check a member constraint on address formation after class completion"
clauses = ["temp.inst","over.over"]
mode = "run"
result = 42
*/
template <class D> struct B {
  constexpr int f() const
    requires requires(D d) { d.n; }
  {
    return static_cast<const D &>(*this).n;
  }
};
struct V : B<V> {
  int n;
};
constexpr auto p = &B<V>::f;
static_assert((V{{}, 42}.*p)() == 42);
int main() {
  V v{{}, 42};
  return (v.*p)();
}
