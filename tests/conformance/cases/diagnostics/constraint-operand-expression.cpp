/* cf-test
purpose = "An initializer using an alias does not replace the named constant in the mapping."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<class T> struct X {
  using P = T *;
  static constexpr int R = sizeof(P);
  int f() const
    requires Count<R>
  {
    return 1;
  }
  int f() const
    requires(Count<sizeof(P)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
