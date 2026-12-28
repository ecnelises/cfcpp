/* cf-test
purpose = "A qualified constant type alias need not make sizeof dependent."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "temp.dep.type"]
mode = "run"
result = 42
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  using P = int;
  static constexpr int Q = sizeof(X::P);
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
  return Y{}.f();
}
