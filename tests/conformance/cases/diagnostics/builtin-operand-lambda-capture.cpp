/* cf-test
purpose = "A closure with a capture cannot supply an indirection operand."
clauses = ["expr.prim.lambda.closure"]
mode = "diagnose"
code = "E.sema"
*/
int main() {
  int i = 42;
  auto f = [i]() { return i; };
  return (*f)(); // cf-fail
}
