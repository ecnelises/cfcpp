/* cf-test
purpose = "Ambiguous overload resolution for the member copy deletes the implicitly declared enclosing copy."
clauses = ["over.match.best", "class.copy.ctor"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct X {
  X() = default;
  X(const X&, int = 1) {}
  X(const X&, double = 2) {}
};
struct Row { X x; };
int main() {
  Row a{};
  Row b = a; // cf-fail
}
