/* cf-test
purpose = "Keep access checks when a parameter has the spelling of a qualifier."
clauses = ["class.access", "dcl.fct.default"]
mode = "diagnose"
code = "E.member.access"
*/
struct S {
  int f(int E = E::v) { return E; } // cf-fail
  class E {
    enum { v = 42 };
  };
};
int main() { return S{}.f(); }
