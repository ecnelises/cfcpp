/* cf-test
purpose = "Match repeated references by identity even when constants have equal values."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
constexpr int x = 42, y = 42;
template<const int &, const int &> struct X {
  static constexpr int v = 2;
};
template<const int &V> struct X<V, V> {
  static constexpr int v = 40;
};
int main() { return X<x, x>::v + X<x, y>::v; }
