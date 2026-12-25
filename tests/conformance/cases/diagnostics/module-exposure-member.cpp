/* cf-test
purpose = "Reject a non-local class in a module interface whose data member exposes a translation-unit-local type"
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_member;
namespace {
struct Local {
  int v;
};
}
export struct Box {
  Local x; // cf-fail
};
