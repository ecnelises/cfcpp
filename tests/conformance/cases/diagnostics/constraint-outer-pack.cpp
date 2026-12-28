/* cf-test
purpose = "Do not replace an enclosing type pack with the explicit types of one specialization."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class... U>
concept Many = (... && (sizeof(U) > 0));
template<class... Ts> struct X {
  template<class V>
  static int f(V v)
    requires Many<Ts...>
  {
    return 1;
  }
  template<class V>
  static int f(V v)
    requires(Many<int, char> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int, char>;
  return Y::f(0); // cf-fail
}
