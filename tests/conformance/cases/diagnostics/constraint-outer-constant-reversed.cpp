/* cf-test
purpose = "A literal and an enclosing constant are distinct even when the dependent constraint is declared last."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<int N>
concept Count = N > 0;
template<int N> struct X {
  template<class V>
  int f(V v) const
    requires Count<4>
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
  return Y{}.f(0); // cf-fail
}
