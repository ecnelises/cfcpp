/* cf-test
purpose = "The member parameter list retains its deduced type."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<class U> struct X {
  template<auto N>
  int f()
    requires Count<sizeof(N)>
  {
    return 1;
  }
  template<auto N>
  int f()
    requires(Count<sizeof(int)> && true)
  {
    return 42;
  }
};
int main() {
  return X<char>{}.f<4>(); // cf-fail
}
