/* cf-test
purpose = "Read the type from the enclosing class parameter list."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<long long N> struct X {
  int f()
    requires Count<sizeof(N)>
  {
    return 1;
  }
  int f()
    requires(Count<sizeof(long long)> && true)
  {
    return 42;
  }
};
int main() { return X<4>{}.f(); }
