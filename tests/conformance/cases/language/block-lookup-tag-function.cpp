/* cf-test
purpose = "Allow a tag and a function to share a name in a block."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
int main() {
  struct F {};
  int F(int);
  return 42;
}
