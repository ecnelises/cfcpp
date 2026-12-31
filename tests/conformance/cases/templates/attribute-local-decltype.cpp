/* cf-test
purpose = "A decltype specifier can follow a leading attribute."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  [[maybe_unused]] decltype(arg) n = arg;
  return n;
}
int main() { return f(42); }
