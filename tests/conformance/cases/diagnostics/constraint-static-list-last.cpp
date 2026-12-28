/* cf-test
purpose = "Keep separate initializers for the second declarator of one static declaration."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  static constexpr int R = 4, Q = sizeof(T);
  int f() const
    requires C<Q>
  {
    return 1;
  }
  int f() const
    requires(C<4> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
