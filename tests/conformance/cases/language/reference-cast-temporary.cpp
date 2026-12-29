/* cf-test
purpose = "A valid direct binding to a converted temporary takes priority over reinterpretation."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() {
  int x = 42;
  const double &d = (const double &)x;
  x = 3;
  return d == 42. ? 42 : 1;
}
