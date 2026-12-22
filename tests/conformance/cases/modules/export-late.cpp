/* cf-test
purpose = "A function introduced with module linkage cannot be exported on a redeclaration"
clauses = ["module.interface"]
mode = "diagnose"
code = "E.module.redeclaration"
*/
export module output;
int helper();
export int helper(); // cf-fail
