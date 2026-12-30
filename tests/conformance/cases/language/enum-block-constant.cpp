/* cf-test
purpose = "Read an enumerator in a constant expression."
clauses = ["stmt.label", "expr.const"]
mode = "run"
result = 42
*/
int main() {
  enum : unsigned { A = 42 };
  constexpr auto v = A;
  static_assert(v == 42);
  return v;
}
