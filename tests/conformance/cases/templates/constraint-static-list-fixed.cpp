/* cf-test
purpose = "A preceding dependent initializer must not affect a fixed second declarator."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "run"
result = 42
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  static constexpr int Q = sizeof(T), R = 4;
  int f() const
    requires C<R>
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
  return Y{}.f();
}
