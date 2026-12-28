/* cf-test
purpose = "A static member template has an enclosing type binding separate from the supplied type."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  template<class V>
  static int f(V v)
    requires A<T>
  {
    return 1;
  }
  template<class V>
  static int f(V v)
    requires(A<int> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y::f(0); // cf-fail
}
