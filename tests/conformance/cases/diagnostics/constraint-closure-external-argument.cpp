/* cf-test
purpose = "A namespace closure can be called with a dependent argument."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
inline constexpr auto fn = [](int n) { return n; };
template<int V>
concept A = (V > 0);
template<int N> struct X {
  static constexpr int Q = ::fn(N);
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
