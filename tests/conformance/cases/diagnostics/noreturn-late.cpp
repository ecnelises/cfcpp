/* cf-test
purpose = "Require noreturn on the first declaration even when the definition cannot return"
clauses = ["dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
column = 3
*/
void f();
[[noreturn]] void f() { for (;;) {} } // cf-fail
int main() {}
