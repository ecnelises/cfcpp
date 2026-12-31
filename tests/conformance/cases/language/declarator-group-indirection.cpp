/* cf-test
purpose = "Accept unary dereference as a cast operand."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() {
  int x = 42;
  return (int)*(&x);
}
