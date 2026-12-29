/* cf-test
purpose = "A reference alias preserves the extent used in a member function parameter."
clauses = ["module.import", "dcl.typedef", "dcl.array"]
units = ["units/semantic_class_binding_reference_alias.cppm"]
mode = "run"
result = 42
*/
import semantic_class_binding_reference_alias;
int main() {
  int a[4] = {42};
  return X<int>{}.f(a);
}
