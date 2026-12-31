/* cf-test
purpose = "Permit a tag declaration after a function of the same name."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
int main() {
  int F(int);
  struct F {};
  return 42;
}
