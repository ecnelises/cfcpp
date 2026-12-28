/* cf-test
purpose = "Convert a fixed integer pattern to the declared unsigned parameter type."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<class, unsigned> struct X {
  static constexpr int v = 2;
};
template<class T> struct X<T, 42> {
  static constexpr int v = 40;
};
int main() { return X<int, 42>::v + X<int, 2u>::v; }
