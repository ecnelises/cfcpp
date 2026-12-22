/* cf-test
purpose = "An object-like macro cannot form a component in the declared module name"
clauses = ["cpp.module"]
mode = "diagnose"
code = "E.module.macro"
*/
#define PART name
export module x.PART; // cf-fail
