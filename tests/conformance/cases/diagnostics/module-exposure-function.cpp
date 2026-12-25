/* cf-test
purpose = "Reject an exported function in a module interface whose signature exposes a translation-unit-local type"
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_fn;
namespace {
struct Local {
  int v;
};
}
export Local make_local(); // cf-fail
