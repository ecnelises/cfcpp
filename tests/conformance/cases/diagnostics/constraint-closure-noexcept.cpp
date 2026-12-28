/* cf-test
purpose = "A nonthrowing class closure still depends on its enclosing class."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept A = (V > 0);
template<int N> struct X {
  static constexpr auto fn = []() noexcept { return 4; };
  static constexpr int Q = fn();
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
