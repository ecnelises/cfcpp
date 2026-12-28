/* cf-test
purpose = "The size of a previously defined namespace closure is known."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
mode = "run"
result = 42
*/
inline constexpr auto fn = []() {};
template<int V>
concept A = (V > 0);
template<int N> struct X {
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
int main() { return X<4>{}.f(); }
