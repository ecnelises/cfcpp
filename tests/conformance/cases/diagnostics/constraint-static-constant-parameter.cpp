/* cf-test
purpose = "A literal initializer is independent of an enclosing parameter with the same value."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<int N> struct X {
  static constexpr int Q = 4;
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
