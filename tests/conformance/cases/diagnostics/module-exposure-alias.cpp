/* cf-test
purpose = "Reject an exported type alias in a module interface that exposes a translation-unit-local type"
clauses = ["basic.link", "module.interface"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module expose_alias;
namespace {
struct Local {
  int v;
};
}
export using Pub = Local; // cf-fail
