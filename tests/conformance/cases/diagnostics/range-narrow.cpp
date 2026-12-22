/* cf-test
purpose = "An unrepresentable integer constant cannot initialize an unsigned char through braces."
clauses = ["dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
*/
unsigned char n{1000000}; // cf-fail
