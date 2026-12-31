/* cf-test
purpose = "Hide a forward declaration with an object."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
int main() {
  class F;
  int F = 42;
  return 42;
}
