/* cf-test
purpose = "Honor a viable explicit conversion function returning a reference."
clauses = ["expr.cast", "class.conv.fct"]
mode = "run"
result = 42
*/
struct X {
  long p;
  int x = 42;
  explicit operator int &() { return x; }
};
int main() {
  X x{};
  return &(int &)x == &x.x ? 42 : 1;
}
