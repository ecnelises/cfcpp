/* cf-test
purpose = "Diagnose a change of language linkage on a variable in a namespace."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.language"
*/
namespace A {
extern "C" int n;
extern "C++" int n; // cf-fail
}
