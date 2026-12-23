/* cf-test
purpose = "Access the current pointer value through a reference to a pointer to const"
clauses = ["dcl.init.ref","conv.qual"]
mode = "run"
result = 42
*/
int main() {
  int i = 42;
  int *p = &i;
  const int *const &r = p;
  int j = 41;
  p = &j;
  return *r + 1;
}
