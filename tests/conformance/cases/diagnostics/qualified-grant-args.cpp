/* cf-test
purpose = "Reject a conversion function with an ordinary parameter."
clauses = ["class.conv.fct"]
mode = "diagnose"
code = "E.conversion.declaration"
*/
struct A {
  operator int();
};
class B {
  friend A::operator int(int); // cf-fail
};
int main() { return 42; }
