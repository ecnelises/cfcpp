/* cf-test
purpose = "A global variable conflicts with a C function in a namespace."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
int item;
namespace A {
extern "C" int item(); // cf-fail
}
