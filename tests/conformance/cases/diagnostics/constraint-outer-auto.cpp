/* cf-test
purpose = "A deduced constant parameter is not a literal during ordering."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<auto N>
concept Number = N > 0;
template<auto N> struct X {
  template<class V>
  int f(V v) const
    requires Number<N>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Number<4> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<4>;
  return Y{}.f(0); // cf-fail
}
