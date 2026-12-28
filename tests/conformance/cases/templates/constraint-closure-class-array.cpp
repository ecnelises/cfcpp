/* cf-test
purpose = "A subscript on a fixed member array remains nondependent."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.prim.lambda.closure"]
mode = "run"
result = 42
*/
template<int V>
concept A = (V > 0);
template<int N> struct X {
  static constexpr int a[2] = {1, 4};
  static constexpr int Q = a[1];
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
