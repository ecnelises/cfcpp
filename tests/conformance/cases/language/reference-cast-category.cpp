/* cf-test
purpose = "A category conversion on the same type retains identity."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() {
  int x = 42;
  int &&r = (int &&)x;
  return &r == &x ? 42 : 1;
}
