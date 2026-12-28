/* cf-test
purpose = "Do not evaluate an expression on an outer constant when comparing constraints."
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
    requires Count<N + 1>
  {
    return 1;
  }
  int f(int v) const
    requires(Count<5> && true)
  {
    return 42;
  }
};
int main() {
  using Y = X<4>;
  return Y{}.f(0); // cf-fail
}
