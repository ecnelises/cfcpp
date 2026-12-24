/* cf-test
purpose = "Test a nondependent explicit condition before checking constraints."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template <class T>
concept Equal = requires(const T &t) { t == t; };
struct Root {
  template <class T>
    requires Equal<T>
  explicit(sizeof(int) == 4) Root(const T &) {}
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
