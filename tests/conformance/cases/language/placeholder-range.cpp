/* cf-test
purpose = "Shadow an iteration variable independently on each pass."
clauses = ["basic.scope.scope", "basic.scope.block"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int a[] = {1, 2};
  int n = 40;
  for (int _ : a) {
    int _ = 1;
    n += _;
  }
  return n;
}
