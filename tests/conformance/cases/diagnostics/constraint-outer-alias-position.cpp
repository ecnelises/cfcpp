/* cf-test
purpose = "Class aliases refer to a particular parameter even if another parameter has the same instantiation."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T, class U> struct X {
  using Q = T;
  template<class V>
  int f(V v) const
    requires A<Q>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<U> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int, int>;
  return Y{}.f(0); // cf-fail
}
