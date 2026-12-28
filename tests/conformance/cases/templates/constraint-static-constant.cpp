/* cf-test
purpose = "Fold a nondependent in-class initializer when comparing concept arguments."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "run"
result = 42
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
    requires(Count<4> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<4>;
  return Y{}.f();
}
