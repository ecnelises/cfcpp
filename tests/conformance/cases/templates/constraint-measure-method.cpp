/* cf-test
purpose = "An unevaluated unary operator uses a member template parameter of known type."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<class U> struct X {
  template<int N>
  int f()
    requires Count<sizeof(+N)>
  {
    return 1;
  }
  template<int N>
  int f()
    requires(Count<sizeof(int)> && true)
  {
    return 42;
  }
};
int main() { return X<char>{}.f<4>(); }
