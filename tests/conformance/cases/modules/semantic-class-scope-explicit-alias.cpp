/* cf-test
purpose = "An alias to the current type can qualify the constant controlling the constructor."
clauses = ["module.import", "dcl.fct.spec"]
units = ["units/semantic_class_scope_explicit_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_scope_explicit_alias;
int main() {
  X<char> s = 21;
  X<int> t(21);
  return s.a + t.a;
}
