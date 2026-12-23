/* cf-test
purpose = "Separate const and mutable requirements on the derived receiver"
clauses = ["temp.inst","over.match.viable"]
mode = "run"
result = 42
*/
template <class D> struct A {
  int f() const
    requires requires(const D &d) { d.get(); }
  {
    return 0;
  }
  int f()
    requires requires(D &d) { d.get(); }
  {
    return 42;
  }
};
struct V : A<V> {
  int get();
};
template <class T>
concept Read = requires(const T &t) { t.f(); };
static_assert(!Read<V>);
int main() {
  V v;
  return v.f();
}
