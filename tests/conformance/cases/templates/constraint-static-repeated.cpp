/* cf-test
purpose = "Two references to the same dependent static member keep a shared mapping."
clauses = ["temp.constr.atomic", "temp.dep.constexpr"]
mode = "run"
result = 42
*/
template<int V>
concept Count = (V > 0);
template<int N> struct X {
  static constexpr int Q = N;
  int f() const
    requires Count<Q>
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
  return Y{}.f();
}
