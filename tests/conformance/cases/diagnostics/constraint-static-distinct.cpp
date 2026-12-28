/* cf-test
purpose = "Distinct declarations do not share a mapping just because one initializes the other."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<int N> struct X {
  static constexpr int Q = N;
  static constexpr int R = Q;
  int f() const
    requires Count<Q>
  {
    return 1;
  }
  int f() const
    requires(Count<R> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<4>;
  return Y{}.f(); // cf-fail
}
