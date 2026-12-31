/* cf-test
purpose = "Reject a cast to function type with a dereference operand."
clauses = ["expr.cast"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  int x = 42;
  return (int()) * (&x); // cf-fail
}
