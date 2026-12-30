/* cf-test
purpose = "A forward class declaration cannot carry a function attribute."
clauses = ["class.pre", "dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
class [[noreturn]] A; // cf-fail
int main() { return 42; }
