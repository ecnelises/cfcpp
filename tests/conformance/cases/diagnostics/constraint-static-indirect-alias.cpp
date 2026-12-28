/* cf-test
purpose = "Retain the earlier value through an injected class alias."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  using S = X;
  static constexpr int R = sizeof(T), Q = S::R;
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
