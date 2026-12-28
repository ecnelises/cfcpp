/* cf-test
purpose = "Discard a partial specialization that would deduce two different types for one parameter."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<class, auto> struct X {
  static constexpr int v = 2;
};
template<class T, T N> struct X<T, N> {
  static constexpr int v = 40;
};
int main() { return X<int, 42u>::v + X<int, 42>::v; }
