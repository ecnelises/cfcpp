/* cf-test
purpose = "Require an accessible copy constructor for the exception type."
clauses = ["expr.prim.id.unqual", "except.throw"]
mode = "diagnose"
code = "E.member.access"
*/
struct X {
  X() {}

protected:
  X(const X &) {}
};
void f() { throw X{}; } // cf-fail
