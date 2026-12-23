/* cf-test
purpose = "An inherited conversion can be named through the derived object."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  operator int() const { return 42; }
};
struct B : X {};
int main() {
  B b;
  return b.operator int();
}
