/* cf-test
purpose = "A C object from another namespace conflicts with an unrelated global variable."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
namespace A {
extern "C" int item;
}
int item; // cf-fail
