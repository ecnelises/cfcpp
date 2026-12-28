/* cf-test
purpose = "Keep a class parameter pack in a static initializer before expansion."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept C = (V > 0);
template<class... T> struct X {
  static constexpr int Q = sizeof...(T);
  int f() const
    requires C<Q>
  {
    return 1;
  }
  int f() const
    requires(C<2> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int, char>;
  return Y{}.f(); // cf-fail
}
