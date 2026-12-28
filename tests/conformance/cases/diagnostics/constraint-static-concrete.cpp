/* cf-test
purpose = "A qualified dependent constant does not denote its instantiated value during ordering."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "temp.dep.type"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int V>
concept Count = (V > 0);
template<int N> struct X {
  static constexpr int Q = N;
  int f() const
    requires Count<X<N>::Q>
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
