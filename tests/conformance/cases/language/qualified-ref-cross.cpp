/* cf-test
purpose = "Compare reference bindings after different standard conversions of the same rank"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
int f(double &&) { return 42; }
int f(const float &) { return 1; }
int main() {
  int i = 1;
  return f(i);
}
