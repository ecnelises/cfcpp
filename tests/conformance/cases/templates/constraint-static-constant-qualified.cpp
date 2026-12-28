/* cf-test
purpose = "Fold a fixed constant named through the injected class."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "temp.dep.type"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<int N> struct X {
  static constexpr int Q = 4;
  int f() const
    requires Count<X::Q>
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
