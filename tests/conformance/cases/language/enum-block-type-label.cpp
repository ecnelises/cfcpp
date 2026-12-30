/* cf-test
purpose = "Preserve identifier labels that share a spelling with a class name."
clauses = ["stmt.label"]
mode = "run"
result = 42
*/
int main() {
  struct Key {};
  goto Key;
Key:
  return 42;
}
