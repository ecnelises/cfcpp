/* cf-test
purpose = "The full template-id and the unqualified name select the same static member."
clauses = ["temp.constr.atomic", "temp.dep.constexpr", "temp.dep.type"]
mode = "run"
result = 42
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
    requires(Count<Q> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<4>;
  return Y{}.f();
}
