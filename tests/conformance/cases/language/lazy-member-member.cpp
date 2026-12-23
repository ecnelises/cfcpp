/* cf-test
purpose = "Use the completed derived type in a base member requirement"
clauses = ["temp.inst","over.match.viable"]
mode = "run"
result = 42
*/
template <class D> struct B {
  int f()
    requires requires(D &d) { d.n; }
  {
    return static_cast<D &>(*this).n;
  }
};
struct V : B<V> {
  int n;
};
int main() {
  V v{{}, 42};
  return v.f();
}
