/* cf-test
purpose = "Different omitted parameters cannot order two constructors with identical source bindings."
clauses = ["over.match.best", "class.copy.ctor"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct X {
  X() = default;
  X(const X&, int = 1) {}
  X(const X&, double = 2) {}
};
int main() {
  X a;
  X b = a; // cf-fail
}
