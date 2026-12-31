/* cf-test
purpose = "An attributed initial declaration remains visible through the switch."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  switch ([[maybe_unused]] T v = arg; v) {
  case 42:
    return v;
  default:
    return 1;
  }
}
int main() { return f(42); }
