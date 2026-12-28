/* cf-test
purpose = "A member template must not merge two equal-valued enclosing type positions."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T, class U> struct X {
  template<class V>
  int f(V v) const
    requires A<T>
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
