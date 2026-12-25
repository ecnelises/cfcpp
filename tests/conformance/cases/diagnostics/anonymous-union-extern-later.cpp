/* cf-test
purpose = "An injected namespace-scope union member cannot be redeclared as a free extern object."
clauses = ["class.union.anon", "basic.link"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
static union { int value; };
extern int value; // cf-fail
int main() { return 42; }
