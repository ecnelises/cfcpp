/* cf-test
purpose = "An outer size query is a dependent expression even when its current value is known."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<int N>
concept Count = N > 0;
template<class T> struct X {
  template<class V>
  static int f(V v)
    requires Count<sizeof(T)>
  {
    return 1;
  }
  template<class V>
  static int f(V v)
    requires(Count<4> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y::f(0); // cf-fail
}
