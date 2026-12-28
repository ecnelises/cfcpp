/* cf-test
purpose = "A size query can remove value dependence from a member initializer."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<int N> struct X {
  static constexpr int S = sizeof(N + 1);
  int f()
    requires Count<S>
  {
    return 1;
  }
  int f()
    requires(Count<4> && true)
  {
    return 42;
  }
};
int main() { return X<4>{}.f(); }
