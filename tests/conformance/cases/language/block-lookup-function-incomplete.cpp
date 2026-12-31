/* cf-test
purpose = "Allow a block function before a class forward declaration."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
int main() {
  int F(int);
  class F;
  return 42;
}
