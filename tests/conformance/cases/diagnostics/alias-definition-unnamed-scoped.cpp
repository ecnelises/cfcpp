/* cf-test
purpose = "Reject an unnamed scoped enumeration in an alias."
clauses = ["dcl.enum"]
mode = "diagnose"
code = "E.enum.name"
*/
using A = enum class { a = 42 }; // cf-fail
int main() { return 42; }
