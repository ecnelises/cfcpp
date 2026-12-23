/* cf-test
purpose = "Observe reassignment through a reference to a multiply qualified pointer"
clauses = ["dcl.init.ref","conv.qual"]
mode = "run"
result = 42
*/
int main() {
  int a = 1, b = 42;
  int *p = &a;
  int *q = &b;
  int **pp = &p;
  const int *const *const &r = pp;
  pp = &q;
  return **r;
}
