/* cf-test
purpose = "Allow a nested block to shadow the loop variable."
clauses = ["stmt.ranged", "basic.scope.block"]
mode = "run"
result = 42
*/
int main() {
  int data[]{19};
  int result = 0;
  for (int item : data) {
    {
      int item = 23;
      result += item;
    }
    result += item;
  }
  return result;
}
