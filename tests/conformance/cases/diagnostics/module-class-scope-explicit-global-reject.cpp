/* cf-test
purpose = "A global qualifier must not erase an imported explicit constructor condition."
clauses = ["module.import", "dcl.fct.spec"]
units = ["units/semantic_class_scope_explicit_global_reject.cppm"]
mode = "diagnose"
code = "E.type.conversion"
*/
import semantic_class_scope_explicit_global_reject;
int main() {

  X<int> x = 42; // cf-fail

  return x.a;
}
