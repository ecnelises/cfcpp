/* cf-test
purpose = "sizeof of a class-local closure cannot use the instantiated type."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept A = (V > 0);
template<int N> struct X {
  static constexpr auto fn = []() {};
  static constexpr int Q = sizeof(fn);
  int f() const
    requires A<Q>
  {
    return 1;
  }
  int f() const
    requires(A<1> && true)
  {
    return 42;
  }
};
int main() {
  return X<4>{}.f(); // cf-fail
}
