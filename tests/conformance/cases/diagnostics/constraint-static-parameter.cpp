/* cf-test
purpose = "A static member initialized by a constant parameter still names a distinct entity."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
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
    requires(Count<N> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<4>;
  return Y{}.f(); // cf-fail
}
