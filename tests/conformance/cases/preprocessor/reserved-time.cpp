/* cf-test
purpose = "Reject modifying the translation time."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#define __TIME__ "23:59:59" // cf-fail
