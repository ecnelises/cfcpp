/* cf-test
purpose = "Select between mutually exclusive trailing constraints"
clauses = ["over.match.viable","temp.constr"]
mode = "run"
result = 42
*/
template <class D> struct B {
  int f() const
    requires requires(D d) { d.n; }
  {
    return 42;
  }
  int f() const
    requires(!requires(D d) { d.n; })
  {
    return 41;
  }
};
struct V : B<V> {
  int n;
};
struct W : B<W> {};
int main() {
  V v{};
  W w{};
  return v.f() + w.f() - 41;
}
