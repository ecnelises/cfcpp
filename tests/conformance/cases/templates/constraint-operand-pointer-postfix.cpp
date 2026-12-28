/* cf-test
purpose = "Apply postfix const at the same position as prefix const."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<class T> struct X {
  using P = T *;
  int f() const
    requires Count<sizeof(P const)>
  {
    return 1;
  }
  int f() const
    requires(Count<sizeof(T *const)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
