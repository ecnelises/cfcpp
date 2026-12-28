/* cf-test
purpose = "A typedef referring to a class parameter is still dependent in the member template."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  typedef T Q;
  template<class V>
  int f(V v) const
    requires A<Q>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<int> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
