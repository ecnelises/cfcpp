/* cf-test
purpose = "Successive attributed declarations can refer to earlier bindings."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  [[maybe_unused]] auto p = arg;
  [[maybe_unused]] auto q = p + 1;
  return q - 1;
}
int main() { return f(42); }
