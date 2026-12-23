/* cf-test
purpose = "A single array lvalue in a list preserves the array reference"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
int f(int (&a)[2]) { return a[0] + a[1]; }
int main() {
  int x[]{20, 22};
  return f({x});
}
