/* cf-test
purpose = "A declaration of a name with internal linkage cannot be exported"
clauses = ["module.interface","basic.link"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module output;
export static int value; // cf-fail
