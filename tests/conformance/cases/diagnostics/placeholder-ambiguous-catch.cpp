/* cf-test
purpose = "Share one scope between the exception declaration and its handler."
clauses = ["basic.scope.scope", "basic.scope.block", "except.handle"]
mode = "diagnose"
code = "E.lookup.ambiguous"
years = [26]
*/
int main() {
  try {
    throw 2;
  } catch (int _) {
    int _ = 42;
    return _; // cf-fail
  }
}
