/* cf-test
purpose = "The size of a dependent pack and a literal are distinct constraint operands."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<int N>
concept Count = N > 0;
template<class... Ts> struct X {
  template<class V>
  static int f(V v)
    requires Count<sizeof...(Ts)>
  {
    return 1;
  }
  template<class V>
  static int f(V v)
    requires(Count<2> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int, char>;
  return Y::f(0); // cf-fail
}
