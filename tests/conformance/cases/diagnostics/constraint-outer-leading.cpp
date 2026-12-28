/* cf-test
purpose = "Keep an enclosing positional type in a leading requires-clause."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<class T> struct X {
  template<class V>
    requires A<T>
  int f(V v) const {
    return 1;
  }
  template<class V>
    requires(A<int> && true)
  int f(V v) const {
    return 42;
  }
};
int main() {
  using Y = X<int>;
  return Y{}.f(0); // cf-fail
}
