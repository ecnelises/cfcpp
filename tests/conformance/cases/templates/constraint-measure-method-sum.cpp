/* cf-test
purpose = "Consider both parameters of the member template during expression typing."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<class U> struct X {
  template<int N, int M>
  int f()
    requires Count<sizeof(N + M)>
  {
    return 1;
  }
  template<int N, int M>
  int f()
    requires(Count<4> && true)
  {
    return 42;
  }
};
int main() { return X<char>{}.f<4, 5>(); }
