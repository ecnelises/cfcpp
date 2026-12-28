/* cf-test
purpose = "Keep a dependent size query distinct from a constant parameter of equal value."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<int N>
concept Count = N > 0;
template<class T, int N> struct X {
  template<class V>
  int f(V v) const
    requires Count<sizeof(T)>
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
  using Y = X<int, 4>;
  return Y{}.f(0); // cf-fail
}
