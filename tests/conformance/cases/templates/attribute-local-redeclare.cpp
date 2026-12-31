/* cf-test
purpose = "A new declaration can reuse the name after an inner block."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  {
    [[maybe_unused]] T n = arg;
    n = 7;
  }
  [[maybe_unused]] int n = arg;
  return n;
}
int main() { return f(42); }
