/* cf-test
purpose = "A nested statement block admits a leading attribute on a pointer."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  if (arg) {
    [[maybe_unused]] auto *v = &arg;
    return *v;
  }
  return 0;
}
int main() { return f(42); }
