/* cf-test
purpose = "Reject a storage class in a defining-type-id."
clauses = ["dcl.typedef"]
mode = "diagnose"
code = "E.alias.specifier"
*/
using A = static int; // cf-fail
int main() { return 42; }
