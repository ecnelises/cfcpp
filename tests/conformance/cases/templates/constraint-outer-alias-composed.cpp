/* cf-test
purpose = "Compose a pointer with a previously declared qualified alias."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  using Q = const T;
  using R = Q *;
  template<class V>
  int f(V v) const
    requires A<R>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<const T *> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
