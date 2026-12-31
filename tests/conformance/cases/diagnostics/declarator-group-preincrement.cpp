/* cf-test
purpose = "Keep prefix increment as the operand of a cast when followed by a variable."
clauses = ["expr.cast"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  int x = 42;
  return (int())++ x; // cf-fail
}
