/* cf-test
purpose = "A conversion returning a prvalue cannot supply a mutable int reference."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
struct X {
  int a = 42;
  operator int() const { return 0; }
};
int main() {
  X x;
  return &(int &)x == &x.a ? 42 : 1;
}
