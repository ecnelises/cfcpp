/* cf-test
purpose = "Reject an array return type in a function typedef."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.type.function"
*/
using A = int[2];
typedef A F(int); // cf-fail
int main() { return 42; }
