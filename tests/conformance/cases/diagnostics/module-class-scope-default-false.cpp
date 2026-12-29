/* cf-test
purpose = "Substitution of false through the static member default leaves no viable overload."
clauses = ["module.import", "temp.param"]
units = ["units/semantic_class_scope_default_false.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_class_scope_default_false;
int main() {
  return X<char>::f(); // cf-fail
}
