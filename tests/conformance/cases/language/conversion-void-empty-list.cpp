/* cf-test
purpose = "Accept empty braces as a void initializer."
clauses = ["expr.type.conv"]
mode = "run"
result = 42
*/
int main() {
  void{};
  return 42;
}
