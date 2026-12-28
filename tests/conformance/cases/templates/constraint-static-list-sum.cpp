/* cf-test
purpose = "The second fixed initializer may name the first constant."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "run"
result = 42
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  static constexpr int R = 4, Q = R + 1;
  int f() const
    requires C<Q>
  {
    return 1;
  }
  int f() const
    requires(C<5> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
