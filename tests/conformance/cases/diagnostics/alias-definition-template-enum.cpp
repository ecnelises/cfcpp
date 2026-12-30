/* cf-test
purpose = "Reject a named enum definition in an alias template."
clauses = ["dcl.typedef", "temp.alias"]
mode = "diagnose"
code = "E.alias.definition"
*/
template<class T> using A = enum E { a }; // cf-fail
int main() { return 42; }
