/* cf-test
purpose = "Bind a converted scalar lvalue through a temporary of the destination type"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
int f(const double &) { return 1; }
int f(double &&) { return 42; }
int main() {
  int i = 1;
  return f(i);
}
