/* cf-test
purpose = "Reject an alternative operator token as a macro name."
clauses = ["cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#undef xor // cf-fail
