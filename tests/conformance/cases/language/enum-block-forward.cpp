/* cf-test
purpose = "Resolve a forward label after finishing the function body."
clauses = ["stmt.label", "stmt.goto"]
mode = "run"
result = 42
*/
int main() {
  goto done;
  return 1;
done:
  return 42;
}
