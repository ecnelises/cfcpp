/* cf-test
purpose = "A reference-unrelated scalar conversion materializes a new object."
clauses = ["expr.static.cast", "dcl.init.ref", "conv.rval"]
mode = "run"
result = 42
*/
int main() {
  short n = 21;
  const int& a = static_cast<const int&>(n);
  int&& b = static_cast<int&&>(n);
  n = 0;
  return a + b;
}
