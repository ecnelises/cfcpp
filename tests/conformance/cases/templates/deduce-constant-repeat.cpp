/* cf-test
purpose = "Require equal types as well as values when deducing one placeholder twice."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<auto...> struct X {
  static constexpr int v = 2;
};
template<auto V> struct X<V, V> {
  static constexpr int v = 40;
};
int main() { return X<42, 42>::v + X<42, 42u>::v; }
