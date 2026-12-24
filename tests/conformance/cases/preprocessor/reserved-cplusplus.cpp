/* cf-test
purpose = "Reject an identical definition of the language version."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#define __cplusplus 202603L // cf-fail
