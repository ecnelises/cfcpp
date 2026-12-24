/* cf-test
purpose = "Reject an object-like likely macro."
clauses = ["macro.names", "cpp.replace"]
mode = "diagnose"
code = "E.cpp.macro"
*/
#define likely 1 // cf-fail
