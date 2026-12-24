/* cf-test
purpose = "Test an explicit condition using a class member."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template <class T>
concept Eq = requires(const T &t) { t == t; };
struct Root {
  static constexpr bool direct = true;
  template <class T>
    requires Eq<T>
  explicit(direct) Root(T) {}
  friend bool operator==(const Root &, const Root &) { return false; }
};
template <class T> struct X {
  bool operator==(const X &) const { return true; }
};
static_assert(Eq<X<Root>>);
int main() { return 42; }
