/* cf-test
purpose = "A namespace-scope class template cannot have C language linkage."
clauses = ["dcl.link", "temp.pre"]
mode = "diagnose"
code = "E.linkage.template"
*/
extern "C" {
template<class T> struct A {}; // cf-fail
}
