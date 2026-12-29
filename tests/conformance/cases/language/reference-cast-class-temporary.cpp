/* cf-test
purpose = "Preserve the temporary produced by a user conversion to an arithmetic value."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
struct X {
  int x = 42;
  operator int() const { return x; }
};
int main() {
  X x;
  const int &t = (const int &)x;
  x.x = 0;
  return t;
}
