/* cf-test
purpose = "A move constructor with a trailing default causes the implicit copy constructor to be deleted."
clauses = ["class.copy.ctor", "dcl.fct.default"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct X {
  X() = default;
  X(X&&, int = 42) {}
};
int main() {
  X x;
  X y = x; // cf-fail
}
