/* cf-test
purpose = "Combine reinterpretation with removal of const on an underlying mutable object."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() {
  int x = 40;
  const int &q = x;
  unsigned &y = (unsigned &)q;
  y += 2;
  return x;
}
