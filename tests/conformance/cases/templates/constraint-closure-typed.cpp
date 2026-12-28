/* cf-test
purpose = "A typed namespace closure can supply a fixed member value."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
mode = "run"
result = 42
*/
inline constexpr auto fn = [](int n) { return n; };
template<int V>
concept A = (V > 0);
template<int N> struct X {
  static constexpr int Q = ::fn(4);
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
int main() { return X<4>{}.f(); }
