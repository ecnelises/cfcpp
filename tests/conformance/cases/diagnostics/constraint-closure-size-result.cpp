/* cf-test
purpose = "Keep a dependent call inside an unevaluated operand."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept A = (V > 0);
template<int N> struct X {
  static constexpr int Q = sizeof([]() { return 4; }());
  int f() const
    requires A<Q>
  {
    return 1;
  }
  int f() const
    requires(A<4> && true)
  {
    return 42;
  }
};
int main() {
  return X<4>{}.f(); // cf-fail
}
