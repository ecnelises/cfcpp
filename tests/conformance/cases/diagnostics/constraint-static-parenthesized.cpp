/* cf-test
purpose = "Parentheses in an initializer do not remove its dependence."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<int N> struct X {
  static constexpr int Q = (N);
  int f() const
    requires Count<Q>
  {
    return 1;
  }
  int f() const
    requires(Count<4> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<4>;
  return Y{}.f(); // cf-fail
}
