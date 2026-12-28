/* cf-test
purpose = "Compare an unqualified expression and its qualified counterpart in sizeof."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof", "temp.dep.type"]
mode = "run"
result = 42
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  static constexpr int Q = sizeof(T);
  int f() const
    requires C<sizeof(Q)>
  {
    return 1;
  }
  int f() const
    requires(C<sizeof(X::Q)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
