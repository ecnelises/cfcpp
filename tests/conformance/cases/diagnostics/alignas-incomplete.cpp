/* cf-test
purpose = "Reject an incomplete class as an alignment operand."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.operand"
*/
struct X;
alignas(X) char x; // cf-fail
