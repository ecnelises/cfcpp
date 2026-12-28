/* cf-test
purpose = "The initializer expression cannot replace a named bound inside sizeof."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  static constexpr int Q = sizeof(T);
  int f() const
    requires C<sizeof(T[Q])>
  {
    return 1;
  }
  int f() const
    requires(C<sizeof(T[sizeof(T)])> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
