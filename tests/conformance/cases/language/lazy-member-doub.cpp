/* cf-test
purpose = "Prefer an eligible constrained overload to its unconstrained peer"
clauses = ["over.match.viable","temp.constr.order"]
mode = "run"
result = 42
*/
template <class D> struct B {
  int f() const { return 4; }
  int f() const
    requires requires(D d) { d.n; }
  {
    return 42;
  }
};
struct V : B<V> {
  int n;
};
int main() {
  V v{};
  return v.f();
}
