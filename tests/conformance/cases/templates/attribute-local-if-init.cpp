/* cf-test
purpose = "Use an attributed init-statement in a selection."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  if ([[maybe_unused]] auto v = arg; v)
    return v;
  return 0;
}
int main() { return f(42); }
