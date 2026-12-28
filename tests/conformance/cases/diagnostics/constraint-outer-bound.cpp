/* cf-test
purpose = "An enclosing bound in a type argument cannot be replaced by the current array extent."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<int N> struct X {
  template<class V>
  int f(V v) const
    requires A<int[N]>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<int[4]> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<4>;
  return Y{}.f(0); // cf-fail
}
