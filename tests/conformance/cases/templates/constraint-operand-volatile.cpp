/* cf-test
purpose = "Apply volatile to the whole pointer alias in alignof."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.alignof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<class T> struct X {
  using P = T *;
  int f() const
    requires Count<alignof(volatile P)>
  {
    return 1;
  }
  int f() const
    requires(Count<alignof(T *volatile)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
