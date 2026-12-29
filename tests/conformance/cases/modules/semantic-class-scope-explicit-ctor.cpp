/* cf-test
purpose = "A static class constant controls direct and implicit construction for two imported specializations."
clauses = ["module.import", "dcl.fct.spec"]
units = ["units/semantic_class_scope_explicit_ctor.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_explicit_ctor;
int main() {
  X<char> s = 21;
  X<int> t(21);
  return s.a + t.a;
}
