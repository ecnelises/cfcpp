/* cf-test
purpose = "A dependent expression and a dependent type-id remain distinct under sizeof."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<class T, T N> struct X {
  int f()
    requires Count<sizeof(N)>
  {
    return 1;
  }
  int f()
    requires(Count<sizeof(T)> && true)
  {
    return 42;
  }
};
int main() {
  return X<int, 4>{}.f(); // cf-fail
}
