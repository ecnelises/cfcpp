/* cf-test
purpose = "A deleted copy constructor with a trailing default prevents implicit memberwise copying."
clauses = ["class.copy.ctor", "dcl.fct.default"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct X {
  X() = default;
  X(const X&, int = 42) = delete;
};
struct Row { X x; };
int main() {
  Row x{};
  Row y = x; // cf-fail
}
