/* cf-test
purpose = "Selecting a private move constructor does not permit retrying an accessible mutable copy."
clauses = ["class.copy.elision", "expr.prim.id.unqual", "class.copy.ctor"]
mode = "diagnose"
code = "E.member.access"
*/
struct X {
  X() = default;
  X(X&) {}
private:
  X(X&&) {}
};
X make(X arg) { return arg; } // cf-fail
