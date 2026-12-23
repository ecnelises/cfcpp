/* cf-test
purpose = "An lvalue pointer cannot bind to an rvalue reference by qualifying its pointee"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
int f(const int *const &) { return 42; }
int f(const int *&&) { return 1; }
int main() {
  int i = 1;
  int *p = &i;
  return f(p);
}
