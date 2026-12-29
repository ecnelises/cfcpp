/* cf-test
purpose = "Prefer a permitted reference initialization for corresponding integral types."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() {
  int x = 42;
  const unsigned &d = (const unsigned &)x;
  x = 3;
  return d;
}
