/* cf-test
purpose = "An alignment specifier cannot transfer indeterminate to an object."
clauses = ["dcl.attr.indet", "dcl.align"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
struct alignas(8) [[indeterminate]] A {}; // cf-fail
int main() { return 42; }
