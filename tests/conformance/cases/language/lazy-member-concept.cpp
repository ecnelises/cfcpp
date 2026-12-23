/* cf-test
purpose = "Do not cache a false concept result while building a base"
clauses = ["temp.inst","temp.constr.atomic"]
mode = "run"
result = 42
*/
template <class D>
concept C = requires(D &d) { d.n; };
template <class D> struct B {
  int f()
    requires C<D>
  {
    return static_cast<D &>(*this).n;
  }
};
struct V : B<V> {
  int n;
};
static_assert(C<V>);
int main() {
  V v{{}, 42};
  return v.f();
}
