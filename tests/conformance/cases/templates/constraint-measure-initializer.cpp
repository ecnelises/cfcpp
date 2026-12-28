/* cf-test
purpose = "A member can have a fixed initializer that measures an enclosing parameter."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<int N> struct X {
  static constexpr int S = sizeof(N);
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
