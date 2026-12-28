/* cf-test
purpose = "Preserve a dependent reference inside the arithmetic passed to a concept."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<int N> struct X {
  static constexpr int Q = N + 1;
  int f() const
    requires Count<Q + 1>
  {
    return 1;
  }
  int f() const
    requires(Count<6> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<4>;
  return Y{}.f(); // cf-fail
}
