/* cf-test
purpose = "Reject copy-initialization when the imported constructor condition is true."
clauses = ["module.import", "dcl.fct.spec"]
units = ["units/semantic_class_scope_explicit_ctor_reject.cppm"]
mode = "diagnose"
code = "E.type.conversion"
*/
import semantic_class_scope_explicit_ctor_reject;
int main() {

  X<int> x = 42; // cf-fail

  return x.a;
}
