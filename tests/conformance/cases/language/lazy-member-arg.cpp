/* cf-test
purpose = "Retain function parameters in the delayed declaration environment"
clauses = ["temp.inst","temp.constr"]
mode = "run"
result = 42
*/
template <class D> struct B {
  int f(int i) const
    requires requires(D d) { d.n(i); }
  {
    return static_cast<const D &>(*this).n(i);
  }
};
struct V : B<V> {
  int n(int x) const { return 40 + x; }
};
int main() {
  V v{};
  return v.f(2);
}
