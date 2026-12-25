/* cf-test
purpose = "Reject a scoped enumeration value as an alignment operand."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.operand"
*/
enum class Width { eight = 8 };
alignas(Width::eight) char x; // cf-fail
