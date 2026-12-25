/* cf-test
purpose = "A function template with internal linkage cannot be exported."
clauses = ["module.interface", "basic.link"]
mode = "diagnose"
code = "E.module.linkage"
*/
export module bad;
export template<class T> static T f(T n) { return n; } // cf-fail
