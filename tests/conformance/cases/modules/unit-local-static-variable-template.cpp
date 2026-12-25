/* cf-test
purpose = "A variable template with internal linkage cannot be exported."
clauses = ["module.interface", "basic.link"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module bad;
export template<class T> static T value = 1; // cf-fail
