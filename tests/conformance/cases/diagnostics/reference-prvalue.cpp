/* cf-test
purpose = "A non-const lvalue reference does not bind to an integer prvalue."
clauses = ["dcl.init.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
int& bad = 42; // cf-fail
