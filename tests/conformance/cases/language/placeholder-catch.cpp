/* cf-test
purpose = "Allow a declaration after a handler placeholder."
clauses = ["basic.scope.scope", "except.handle"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  try {
    throw 2;
  } catch (int _) {
    int _ = 1;
    return 42;
  }
}
