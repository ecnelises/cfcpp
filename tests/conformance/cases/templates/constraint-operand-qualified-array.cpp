/* cf-test
purpose = "Preserve a qualified element alias when forming an array."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof", "temp.dep.type"]
mode = "run"
result = 42
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  using P = T *;
  int f() const
    requires C<sizeof(typename X<T>::P[2])>
  {
    return 1;
  }
  int f() const
    requires(C<sizeof(T *[2])> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
