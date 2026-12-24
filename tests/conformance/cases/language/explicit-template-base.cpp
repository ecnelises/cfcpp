/* cf-test
purpose = "Exclude an explicit inherited constructor before checking its constraints."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template <class T>
concept Equal = requires(const T &t) { t == t; };
struct Base {
  template <class T>
    requires Equal<T>
  explicit Base(const T &) {}
};
struct Root : Base {
  using Base::Base;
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
