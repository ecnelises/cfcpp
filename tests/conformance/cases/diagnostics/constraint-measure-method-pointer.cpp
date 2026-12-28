/* cf-test
purpose = "A pointer based on a dependent type retains that dependence."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
inline int v = 4;
template<int V>
concept Count = (V > 0);
template<class U> struct X {
  template<class T, T *N>
  int f()
    requires Count<sizeof(N)>
  {
    return 1;
  }
  template<class T, T *N>
  int f()
    requires(Count<sizeof(int *)> && true)
  {
    return 42;
  }
};
int main() {
  return X<char>{}.f<int, &v>(); // cf-fail
}
