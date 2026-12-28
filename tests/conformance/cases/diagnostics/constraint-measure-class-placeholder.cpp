/* cf-test
purpose = "A class specialization must not supply a concrete type during normalization."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "expr.sizeof"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<auto N> struct X {
  int f()
    requires Count<sizeof(N)>
  {
    return 1;
  }
  int f()
    requires(Count<sizeof(int)> && true)
  {
    return 42;
  }
};
int main() {
  return X<4>{}.f(); // cf-fail
}
