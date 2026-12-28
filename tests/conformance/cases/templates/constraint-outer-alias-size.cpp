/* cf-test
purpose = "Preserve the enclosing parameter inside a size query on a class alias."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<int N>
concept Count = N > 0;
template<class T> struct X {
  using Q = T;
  template<class V>
  int f(V v) const
    requires Count<sizeof(Q)>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Count<sizeof(T)> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
