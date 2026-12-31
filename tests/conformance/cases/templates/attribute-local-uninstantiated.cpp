/* cf-test
purpose = "A valid local in an unused template resolves at definition."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  [[maybe_unused]] int v = arg;
  return v;
}
int main() { return 42; }
