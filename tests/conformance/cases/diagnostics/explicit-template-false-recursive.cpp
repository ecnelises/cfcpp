/* cf-test
purpose = "Check constraints on a constructor with a constant false condition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.constr.atomic"]
mode = "diagnose"
code = "E.constraint.recursive"
*/
template <class T>
concept Equal = requires(const T &t) { t == t; }; // cf-fail
struct Root {
  template <class T>
    requires Equal<T>
  explicit(false) Root(const T &) {}
  friend bool operator==(const Root &, const Root &) { return true; }
};
template <class T> struct Wrap {
  bool operator==(const Wrap &) const { return true; }
};
static_assert(Equal<Wrap<Root>>);
int main() {
  Wrap<Root> w;
  return w == w ? 42 : 0;
}
