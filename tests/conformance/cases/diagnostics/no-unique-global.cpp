/* cf-test
purpose = "Reject no_unique_address on an object in namespace scope"
clauses = ["dcl.attr.nouniqueaddr"]
mode = "diagnose"
code = "E.attribute.no_unique_address"
column = 3
*/
[[no_unique_address]] int n; // cf-fail
int main() { return n; }
