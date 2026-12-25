/* cf-test
purpose = "A namespace member of an anonymous union conflicts with an earlier extern declaration of the same type."
clauses = ["class.union.anon", "basic.link"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
extern int value;
static union { int value; }; // cf-fail
int main() { return 42; }
