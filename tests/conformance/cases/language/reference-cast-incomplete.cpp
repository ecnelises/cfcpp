/* cf-test
purpose = "An intermediate reference to an incomplete class does not construct one."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
struct X;
int main() {
  int x = 42;
  X &r = (X &)x;
  return &(int &)r == &x ? 42 : 1;
}
