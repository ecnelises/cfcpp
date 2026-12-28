/* cf-test
purpose = "An auto member initialized by a dependent query retains that dependence."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  static constexpr auto Q = sizeof(T);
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
