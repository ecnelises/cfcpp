/* cf-test
purpose = "Let each branch independently shadow a placeholder."
clauses = ["basic.scope.scope", "basic.scope.block"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  if (int _ = 0) {
    int _ = 1;
    return _;
  } else {
    int _ = 42;
    return _;
  }
}
