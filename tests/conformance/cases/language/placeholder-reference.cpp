/* cf-test
purpose = "Allow a reference to follow another local placeholder."
clauses = ["basic.scope.scope"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int n = 42;
  int &_ = n;
  long _ = 0;
  return n;
}
