/* cf-test
purpose = "Check a static member after its derived argument defines a constant"
clauses = ["temp.inst","temp.constr"]
mode = "run"
result = 42
*/
template <class D> struct B {
  static constexpr int get()
    requires requires { D::n; }
  {
    return D::n;
  }
};
struct V : B<V> {
  static constexpr int n = 42;
};
static_assert(V::get() == 42);
int main() { return V::get(); }
