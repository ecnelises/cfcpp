/* cf-test
purpose = "A fixed default for an external generic lambda is independent of the class."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
mode = "run"
result = 42
*/
inline constexpr auto fn = []<class T = void>() { return 4; };
template<int V>
concept A = (V > 0);
template<int N> struct X {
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
int main() { return X<4>{}.f(); }
