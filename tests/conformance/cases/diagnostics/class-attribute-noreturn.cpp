/* cf-test
purpose = "A class definition cannot be declared noreturn."
clauses = ["class.pre", "dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
struct [[noreturn]] A {}; // cf-fail
int main() { return 42; }
