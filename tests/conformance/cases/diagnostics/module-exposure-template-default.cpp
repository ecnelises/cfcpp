/* cf-test
purpose = "Reject a template default type argument in a module interface that exposes a translation-unit-local type"
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_tmpl_default;
namespace {
struct Local {
  int v;
};
}
export template <class T = Local> struct S { // cf-fail
  int n;
};
