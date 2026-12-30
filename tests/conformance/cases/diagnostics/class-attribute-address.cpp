/* cf-test
purpose = "A class definition cannot carry no_unique_address."
clauses = ["class.pre", "dcl.attr.nouniqueaddr"]
mode = "diagnose"
code = "E.attribute.no_unique_address"
*/
struct [[no_unique_address]] A {}; // cf-fail
int main() { return 42; }
