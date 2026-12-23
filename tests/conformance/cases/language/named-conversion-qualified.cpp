/* cf-test
purpose = "A base qualifier on a conversion function suppresses virtual dispatch."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  virtual operator int() const { return 42; }
};
struct B : X {
  operator int() const override { return 1; }
};
int main() {
  B b;
  return b.X::operator int();
}
