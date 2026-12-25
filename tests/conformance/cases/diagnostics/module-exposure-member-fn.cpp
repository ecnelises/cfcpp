/* cf-test
purpose = "Reject an in-class member function definition in a module interface whose body exposes a TU-local variable"
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_member_fn;
namespace {
int secret = 7;
}
export struct Box {
  int get() const { return secret; } // cf-fail
};
