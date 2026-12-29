/* cf-test
purpose = "Require the definition to match the cv-qualified member declaration."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.member.definition"
*/
typedef int F(int) const;
struct S {
  F f;
};
int S::f(int n) { return n; } // cf-fail
int main() { return 42; }
