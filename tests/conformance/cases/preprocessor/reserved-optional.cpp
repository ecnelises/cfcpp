/* cf-test
purpose = "Reject a directive on a conditionally defined standard name."
clauses = ["cpp.predefined"]
mode = "diagnose"
code = "E.cpp.macro"
years = [26]
*/
#define __STDC__ 1 // cf-fail
