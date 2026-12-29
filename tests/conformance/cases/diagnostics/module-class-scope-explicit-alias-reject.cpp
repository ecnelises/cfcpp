/* cf-test
purpose = "A true alias-qualified condition excludes the conversion from copy-initialization."
clauses = ["module.import", "dcl.fct.spec"]
units = ["units/semantic_class_scope_explicit_alias_reject.cppm"]
mode = "diagnose"
code = "E.type.conversion"
*/
import semantic_class_scope_explicit_alias_reject;
int main() {

  int x = X<int>{}; // cf-fail

  return x;
}
