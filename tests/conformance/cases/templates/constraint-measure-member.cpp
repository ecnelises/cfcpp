/* cf-test
purpose = "Promote a static member of known type inside sizeof."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<int N> struct X {
  static constexpr int S = N;
  int f()
    requires Count<sizeof(+S)>
  {
    return 1;
  }
  int f()
    requires(Count<sizeof(int)> && true)
  {
    return 42;
  }
};
int main() { return X<4>{}.f(); }
