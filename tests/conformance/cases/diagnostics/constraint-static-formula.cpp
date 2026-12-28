/* cf-test
purpose = "A static member and the expression that initialized it are distinct arguments."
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
    requires(Count<N + 1> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<4>;
  return Y{}.f(); // cf-fail
}
