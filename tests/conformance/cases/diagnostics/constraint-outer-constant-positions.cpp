/* cf-test
purpose = "Two enclosing value parameters are distinct despite equal arguments."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<int N>
concept Count = N > 0;
template<int N, int M> struct X {
  template<class V>
  int f(V v) const
    requires Count<N>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(Count<M> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<4, 4>;
  return Y{}.f(0); // cf-fail
}
