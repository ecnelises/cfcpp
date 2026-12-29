/* cf-test
purpose = "Round trip a pointer object through a reference to another pointer type."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() {
  int i = 41, j = 42;
  int *p = &i;
  unsigned *&a = (unsigned *&)p;
  auto &q = (int *&)a;
  q = &j;
  return *p;
}
