/* cf-test
purpose = "Remove a qualifier without changing identity."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() {
  int x = 42;
  const int &q = x;
  int &r = (int &)q;
  return &r == &x ? 42 : 1;
}
