/* cf-test
purpose = "Reject parenthesized array conversions even with several arguments"
clauses = ["expr.type.conv", "dcl.init"]
mode = "diagnose"
code = "E.type.array"
*/
using A = int[];
int n = sizeof(A(1, 2, 3)); // cf-fail
