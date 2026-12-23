/* cf-test
purpose = "Bind an array decay result to the preferred pointer rvalue reference"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
int f(int *const &p) { return *p + 1; }
int f(int *&&p) { return *p; }
int main() {
  int a[]{42};
  return f(a);
}
