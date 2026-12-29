/* cf-test
purpose = "Do not bind a non-throwing function pointer to a potentially throwing function."
clauses = ["except.spec"]
mode = "diagnose"
code = "E.type.conversion"
*/
typedef int Q(int n) noexcept;
int f(int n) { return n; }
int main() {
  Q *p = f; // cf-fail
  return p(42);
}
