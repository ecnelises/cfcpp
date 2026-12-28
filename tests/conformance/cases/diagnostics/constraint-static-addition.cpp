/* cf-test
purpose = "Preserve dependence through arithmetic in a static initializer."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<int N> struct X {
  static constexpr int Q = N + 1;
  int f() const
    requires Count<Q>
  {
    return 1;
  }
  int f() const
    requires(Count<5> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<4>;
  return Y{}.f(); // cf-fail
}
