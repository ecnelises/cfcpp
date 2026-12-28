/* cf-test
purpose = "An enclosing constant parameter keeps a different mapping from an equal literal."
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.atomic"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T>
concept A = sizeof(T) > 0;
template<int N>
concept Count = N > 0;
template<int N> struct X {
  int f(int v) const
    requires Count<N>
  {
    return 1;
  }
  int f(int v) const
    requires(Count<4> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<4>;
  return Y{}.f(0); // cf-fail
}
