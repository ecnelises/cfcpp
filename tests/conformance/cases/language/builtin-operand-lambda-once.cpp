/* cf-test
purpose = "Evaluate the expression producing an empty closure exactly once."
clauses = ["expr.prim.lambda.closure"]
mode = "run"
result = 42
*/
int calls;
auto make() {
  ++calls;
  return [] { return 41; };
}
int main() {
  int a = (*make())();
  return a + calls;
}
