/* cf-test
purpose = "Reject an explicitly inline in-class member function definition whose body exposes a TU-local variable."
clauses = ["basic.link", "dcl.inline", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_member_fn;
namespace {
int secret = 7;
}
export struct Box {
  inline int get() const { return secret; } // cf-fail
};
