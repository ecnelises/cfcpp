/* cf-test
purpose = "An alignment specifier does not change the target of noreturn."
clauses = ["class.pre", "dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
struct alignas(8) [[noreturn]] A {}; // cf-fail
int main() { return 42; }
