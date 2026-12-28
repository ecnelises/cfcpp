/* cf-test
purpose = "Preserve a type alias referenced by a static initializer."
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
    requires(Count<8> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
