/* cf-test
purpose = "An lvalue-reference result denotes the original object even for an xvalue operand."
clauses = ["expr.reinterpret.cast"]
mode = "run"
result = 42
*/
int main() {
  int n = 2;
  unsigned &r = reinterpret_cast<unsigned &>(static_cast<int &&>(n));
  r = 42;
  return n;
}
