/* cf-test
purpose = "Evaluate a constexpr function for a static assertion in a discarded statement."
clauses = ["stmt.if", "expr.const"]
mode = "run"
result = 42
*/
template<class T> constexpr int g(T) { return 42; }
int main() {
  if constexpr (false)
    static_assert(g(0) == 42);
  return 42;
}
