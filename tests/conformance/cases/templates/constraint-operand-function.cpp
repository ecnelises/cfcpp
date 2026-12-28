/* cf-test
purpose = "The parameter and return types remain inside the pointed-to function type."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<class T> struct X {
  using P = T(T);
  int f() const
    requires Count<sizeof(P *)>
  {
    return 1;
  }
  int f() const
    requires(Count<sizeof(T (*)(T))> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
