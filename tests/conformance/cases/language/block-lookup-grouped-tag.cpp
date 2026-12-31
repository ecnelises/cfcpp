/* cf-test
purpose = "Preserve a class tag when declaring a grouped function."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
int main() {
  struct F;
  void(F());
  return 42;
}
