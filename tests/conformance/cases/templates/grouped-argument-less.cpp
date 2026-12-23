/* cf-test
purpose = "Separate a parenthesized less-than expression from the next argument"
clauses = ["temp.names","temp.arg"]
mode = "run"
result = 42
hosted = false
*/
template <bool C, class T> struct X {
  static constexpr int n = C ? 42 : 1;
};
int main() { return X<(1 < 2), int>::n; }
