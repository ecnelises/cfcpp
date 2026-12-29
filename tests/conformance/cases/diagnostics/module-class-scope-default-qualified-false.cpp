/* cf-test
purpose = "A globally qualified class member can disable a constrained member template."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_qualified_false.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_class_scope_default_qualified_false;
int main() {
  return X<char>::f(); // cf-fail
}
