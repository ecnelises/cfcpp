/* cf-test
purpose = "Require a previously declared member enum."
clauses = ["dcl.type.elab", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct A {};
enum A::E e; // cf-fail
int main() { return 42; }
