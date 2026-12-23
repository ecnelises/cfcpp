/* cf-test
purpose = "A left shift inside parentheses does not affect angle depth"
clauses = ["temp.names","temp.arg"]
mode = "run"
result = 42
hosted = false
*/
template <int K, class T> struct C {
  static constexpr int v = K;
};
int main() { return C<(1 << 2) + 38, int>::v; }
