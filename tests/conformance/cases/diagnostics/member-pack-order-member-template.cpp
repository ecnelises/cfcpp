/* cf-test
purpose = "A member function template also distinguishes a fixed argument from a class pack."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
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
    requires(Many<int> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y::f(0); // cf-fail
}
