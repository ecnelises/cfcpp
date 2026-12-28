/* cf-test
purpose = "Match a fixed declared parameter type against a deduced specialization argument."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<auto N> struct X {
  static constexpr int v = 2;
};
template<int V> struct X<V> {
  static constexpr int v = 40;
};
int main() { return X<42u>::v + X<42>::v; }
