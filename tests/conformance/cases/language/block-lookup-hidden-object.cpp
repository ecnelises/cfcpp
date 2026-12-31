/* cf-test
purpose = "Recover a tag hidden by an object through elaborated lookup."
clauses = ["basic.lookup.elab", "dcl.type.elab"]
mode = "run"
result = 42
*/
int main() {
  struct F {};
  int F = 42;
  struct F inst;
  return 42;
}
