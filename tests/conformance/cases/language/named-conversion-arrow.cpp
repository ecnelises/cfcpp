/* cf-test
purpose = "Invoke a conversion member through a pointer."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  operator int() const { return 42; }
};
int main() {
  X x;
  auto p = &x;
  return p->operator int();
}
