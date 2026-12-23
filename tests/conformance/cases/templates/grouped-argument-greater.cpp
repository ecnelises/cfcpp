/* cf-test
purpose = "A relational greater-than inside parentheses does not close the template-id"
clauses = ["temp.names","temp.arg"]
mode = "run"
result = 42
hosted = false
*/
template <int K, int J> struct X {
  static constexpr int n = K + J;
};
int main() { return X<(40 > 19), 41>::n; }
