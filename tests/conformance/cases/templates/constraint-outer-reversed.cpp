/* cf-test
purpose = "Prefer the refined constraint with a class alias even when declared first."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  using Q = T;
  template<class V>
  int f(V v) const
    requires(A<T> && true)
  {
    return 42;
  }
  template<class V>
  int f(V v) const
    requires A<Q>
  {
    return 1;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
