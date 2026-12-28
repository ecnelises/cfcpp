/* cf-test
purpose = "An outer alignment query must not be evaluated against the instantiation during ordering."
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
  int f(V v) const
    requires Count<alignof(T)>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Count<4> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
