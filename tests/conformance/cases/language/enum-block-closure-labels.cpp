/* cf-test
purpose = "Allow a closure and enclosing function to have their own labels."
clauses = ["stmt.label", "expr.prim.lambda"]
mode = "run"
result = 42
*/
int main() {
  goto ready;
ready:
  return []() {
    goto ready;
  ready:
    return 42;
  }();
}
