/* cf-test
purpose = "An enclosing constant parameter keeps its position in the member overload set."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "run"
result = 42
*/
template<class T>
concept A = sizeof(T) > 0;
template<int N>
concept Count = N > 0;
template<int N> struct X {
  template<class V>
  int f(V v) const
    requires Count<N>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Count<N> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<4>;
  return Y{}.f(0);
}
