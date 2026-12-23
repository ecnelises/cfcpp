/* cf-test
purpose = "A size comparison does not absorb subsequent type arguments"
clauses = ["temp.names","temp.arg"]
mode = "run"
result = 42
hosted = false
*/
template <bool C, class A, class B> struct X {
  static constexpr int n = C ? 42 : 1;
};
int main() { return X<(sizeof(int) < sizeof(long long)), int, long>::n; }
