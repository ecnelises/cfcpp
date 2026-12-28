/* cf-test
purpose = "Match a size query on a class alias with a query contributed by a named concept."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<int N>
concept Count = N > 0;
template<class T>
concept Kind = Count<sizeof(T)>;
template<class T> struct X {
  using Q = T;
  int f(int v) const
    requires Count<sizeof(Q)>
  {
    return 1;
  }
  int f(int v) const
    requires(Kind<T> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0);
}
