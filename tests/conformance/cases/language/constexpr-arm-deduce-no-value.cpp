/* cf-test
purpose = "Infer void when there are no non-discarded returns."
clauses = ["dcl.spec.auto", "stmt.return"]
mode = "run"
result = 42
*/
auto f() {
  if constexpr (false)
    return 4;
}
int main() {
  f();
  return 42;
}
