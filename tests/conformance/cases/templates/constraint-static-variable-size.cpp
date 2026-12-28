/* cf-test
purpose = "A dependent initializer does not make the size of a fixed integer type dependent."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "run"
result = 42
*/
template<int V>
concept C = (V > 0);
template<class T> struct X {
  static constexpr int R = sizeof(T), Q = sizeof(R);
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
