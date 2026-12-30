/* cf-test
purpose = "The type definition in an alias cannot be declared noreturn."
clauses = ["class.pre", "dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
using A = struct [[noreturn]] B {}; // cf-fail
int main() { return 42; }
