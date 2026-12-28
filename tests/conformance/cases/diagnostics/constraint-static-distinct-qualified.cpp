/* cf-test
purpose = "Keep the declaration identity of each named constant across qualified lookup."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<int N> struct X {
  static constexpr int Q = N;
  static constexpr int R = Q;
  int f() const
    requires Count<X::R>
  {
    return 1;
  }
  int f() const
    requires(Count<Q> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<4>;
  return Y{}.f(); // cf-fail
}
