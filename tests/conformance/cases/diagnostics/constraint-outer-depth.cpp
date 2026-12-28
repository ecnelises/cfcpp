/* cf-test
purpose = "The first parameter of the class differs from the first parameter of its member template."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  template<class V>
  int f(V v) const
    requires A<T>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<V> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
