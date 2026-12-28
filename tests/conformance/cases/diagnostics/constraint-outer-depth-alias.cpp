/* cf-test
purpose = "An identity alias does not merge positions in two template heads."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> using Id = T;
template<class T> struct X {
  template<class V>
  int f(V v) const
    requires A<Id<T>>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<Id<V>> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
