/* cf-test
purpose = "Reject indeterminate on a forward declaration."
clauses = ["dcl.attr.indet", "class.pre"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
class [[indeterminate]] A; // cf-fail
int main() { return 42; }
