/* cf-test
purpose = "Returning nullptr cannot copy-initialize a bool result."
clauses = ["dcl.init", "conv.bool", "stmt.return"]
mode = "diagnose"
code = "E.type.conversion"
*/
bool f() { return nullptr; } // cf-fail
