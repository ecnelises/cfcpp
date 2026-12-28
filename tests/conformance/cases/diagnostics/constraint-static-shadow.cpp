/* cf-test
purpose = "A global constant with the same name must not supply the member's identity."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
constexpr int Q = 4;
template<int V>
concept Count = (V > 0);
template<int N> struct X {
  static constexpr int Q = N;
  int f() const
    requires Count<Q>
  {
    return 1;
  }
  int f() const
    requires(Count<::Q> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<4>;
  return Y{}.f(); // cf-fail
}
