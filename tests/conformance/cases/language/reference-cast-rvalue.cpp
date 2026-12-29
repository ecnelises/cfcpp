/* cf-test
purpose = "An rvalue reference to a converted integer observes the converted value."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() {
  int x = 42;
  unsigned &&r = (unsigned &&)x;
  x = 3;
  return r;
}
